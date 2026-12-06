#include "pch.h"
#include "GameController.h"
#include "PillarBlock.h"
#include "CubeBlock.h"
#include "Block.h"
#include "GameEntity.h"
#include "HeavyProjectile.h"
#include "Projectile.h"
#include "StandardProjectile.h"
#include "raylib.h"

FSM::GameController::GameController()
    : m_state_machine(m_start_state, m_playing_state,
        m_game_over_state),
      m_orbit_camera(MakeOrbitSettings()),
      m_damage_system(&m_scene_objects)
{
    m_ground.direction = cyclone::Vector3(0, 1, 0);
    m_ground.offset = 0;
    m_camera_manager.Register(CameraManager::kOrbit, &m_orbit_camera);
    m_camera_manager.SetActive(CameraManager::kOrbit);
}

FSM::GameController::~GameController()
{
    m_scene_objects.clear(m_physics_world);
    m_physics_world.Clear();
}

void FSM::GameController::Start()
{
    m_state_machine.ChangeState(GameState::kStart, *this);
}

void FSM::GameController::Update()
{
    m_state_machine.Update(*this);
}

void FSM::GameController::UpdatePlaying()
{
    m_physics_world.Step(kFixedStep);
    m_scene_objects.flushRemovals(m_physics_world);
    CheckCageAndSettling();
}

void FSM::GameController::RebuildScene()
{
    m_physics_world.ResetCollisionHistory();
    m_scene_objects.clear(m_physics_world);
    m_physics_world.Clear();

    m_block_ids.clear();
    m_projectile_ids.clear();
    m_block_ids.push_back(m_scene_objects.createEntity<PillarBlock>());
    m_block_ids.push_back(m_scene_objects.createEntity<CubeBlock>());
    const EntityId cage_id = m_scene_objects.createEntity<CageBlock>();
    m_block_ids.push_back(cage_id);

    m_physics_world.RegisterPlane(m_ground);
    m_scene_objects.registerAll(m_physics_world);

    // Clear() du monde vide aussi les abonnes : on se reabonne ici.
    m_damage_system.Clear();
    m_damage_system.AddCage(cage_id, CageBlock::kBreakThreshold);
    m_physics_world.Subscribe(m_damage_system);
    m_audio_feedback.Reset();
    m_physics_world.Subscribe(m_audio_feedback);

    m_remaining_rounds = 3;
    m_remaining_cages = 1;
    m_score = 0;
    m_rest_time = 0.0;
    m_settling_time = 0.0;
    m_game_over_state.SetResult(GameResult::kLose);

    m_launcher.Reset();
    m_camera_manager.Reset();
    m_aim_preview = TrajectoryResult{};
}

void FSM::GameController::DrawScene() const
{
    m_scene_objects.drawAll();
    DrawLauncher();
    if (CanFire())
    {
        m_predictor.Draw(m_aim_preview);
    }
}

void FSM::GameController::HandleEnter()
{
    if (GetCurrentState() == GameState::kStart)
    {
        m_state_machine.ChangeState(GameState::kPlaying, *this);
    }
}

void FSM::GameController::HandleRestart()
{
    if (GetCurrentState() != GameState::kStart)
    {
        m_state_machine.ChangeState(GameState::kStart, *this);
    }
}

FSM::GameState FSM::GameController::GetCurrentState() const
{
    return m_state_machine.GetCurrentState();
}

FSM::GameResult FSM::GameController::GetResult() const
{
    return m_game_over_state.GetResult();
}

void FSM::GameController::OnCageDestroyed()
{
    if (GetCurrentState() != GameState::kPlaying ||
        m_remaining_cages == 0)
    {
        return;
    }

    m_remaining_cages = 0;
    m_score += 100;

    m_game_over_state.SetResult(GameResult::kWin);
    m_state_machine.ChangeState(GameState::kGameOver, *this);
    if (m_sounds != nullptr)
    {
        m_sounds->PlayWin();
    }
}

int FSM::GameController::GetRemainingCages() const
{
    return m_remaining_cages;
}

int FSM::GameController::GetScore() const
{
    return m_score;
}

int FSM::GameController::GetRemainingRounds() const
{
    return m_remaining_rounds;
}

void FSM::GameController::UpdateSettling(
    double _dt, bool _projectile_active, bool _bodies_settled)
{
    if (GetCurrentState() != GameState::kPlaying ||
        m_remaining_rounds > 0 || _projectile_active)
    {
        m_rest_time = 0.0;
        m_settling_time = 0.0;
        return;
    }

    m_settling_time += _dt;
    m_rest_time = _bodies_settled ? m_rest_time + _dt : 0.0;

    if (m_rest_time >= kMinRestTime - 1e-9 ||
        m_settling_time >= kMaxSettlingTime - 1e-9)
    {
        m_game_over_state.SetResult(GameResult::kLose);
        m_state_machine.ChangeState(GameState::kGameOver, *this);
        if (m_sounds != nullptr)
        {
            m_sounds->PlayLose();
        }
    }
}

bool FSM::GameController::CanFire() const
{
    return GetCurrentState() == GameState::kPlaying &&
        m_remaining_rounds > 0;
}

void FSM::GameController::OnShotFired()
{
    if (!CanFire())
    {
        return;
    }

    --m_remaining_rounds;
    if (m_sounds != nullptr)
    {
        m_sounds->PlayShot();
    }
}

// Seule lecture du clavier et de la souris de toute l'image.
InputSnapshot FSM::GameController::CaptureInput() const
{
    return m_input.Capture();
}

// Pendant la partie : camera, visee, tir, puis apercu de trajectoire.
void FSM::GameController::HandlePlayingInput(
    const InputSnapshot& _input, float _dt)
{
    if (GetCurrentState() != GameState::kPlaying)
    {
        return;
    }
    m_camera_manager.Update(_input, _dt);
    m_launcher.Aim(_input, _dt);
    if (_input.pressed[InputSnapshot::kFire] && CanFire())
    {
        FireProjectile(m_launcher.GetShotSettings());
    }
    UpdateAimPreview();
}

void FSM::GameController::SetSoundBank(IAudioCommands* _sounds)
{
    m_sounds = _sounds;
    m_damage_system.SetAudio(_sounds);
    m_audio_feedback.SetAudio(_sounds);
}

Camera3D FSM::GameController::GetCamera() const
{
    return m_camera_manager.GetCamera();
}

const Launcher& FSM::GameController::GetLauncher() const
{
    return m_launcher;
}

// Cadrage de depart : on voit le lanceur (x = -8) et la tour (x = 0).
OrbitSettings FSM::GameController::MakeOrbitSettings()
{
    OrbitSettings settings;
    settings.target = Vector3{-3.0f, 1.5f, 0.0f};
    settings.distance = 16.0f;
    return settings;
}

// Cree le projectile choisi, le lance (vitesse = direction x vitesse)
// et l'ajoute a la simulation physique.
void FSM::GameController::FireProjectile(const ShotSettings& _shot)
{
    const EntityId id = _shot.projectile_kind == ProjectileKind::kHeavy
        ? m_scene_objects.createEntity<HeavyProjectile>()
        : m_scene_objects.createEntity<StandardProjectile>();
    GameEntity* entity = m_scene_objects.get(id);
    if (entity == nullptr)
    {
        return;
    }
    // On vient de creer un projectile de ce type : la conversion est sure.
    Projectile* projectile = static_cast<Projectile*>(entity);
    projectile->fire(_shot.origin, _shot.direction * _shot.speed);
    projectile->registerPhysics(m_physics_world);
    m_projectile_ids.push_back(id);
    OnShotFired();
}

// Photos des blocs actuels, puis prevision du tir vise.
void FSM::GameController::UpdateAimPreview()
{
    m_predictor.SetObstacles(ReadObstacleSnapshots());
    m_aim_preview = m_predictor.PredictUntilFirstContact(
        m_launcher.GetShotSettings());
}

// Copie en lecture seule de la forme et de la pose de chaque bloc.
std::vector<ObstacleSnapshot>
FSM::GameController::ReadObstacleSnapshots() const
{
    std::vector<ObstacleSnapshot> snapshots;
    for (const EntityId& id : m_block_ids)
    {
        const GameEntity* entity = m_scene_objects.get(id);
        if (entity == nullptr)
        {
            continue;
        }
        // m_block_ids ne contient que des blocs : la conversion est sure.
        const Block* block = static_cast<const Block*>(entity);
        ObstacleSnapshot snapshot;
        snapshot.half_size = block->box().halfSize;
        snapshot.position = block->body().getPosition();
        snapshot.orientation = block->body().getOrientation();
        snapshots.push_back(snapshot);
    }
    return snapshots;
}

// Petit socle a l'origine du tir, pour reperer le lanceur.
void FSM::GameController::DrawLauncher() const
{
    const cyclone::Vector3 origin = m_launcher.GetShotSettings().origin;
    DrawCube(Vector3{static_cast<float>(origin.x),
                     static_cast<float>(origin.y) - 0.5f,
                     static_cast<float>(origin.z)},
             0.8f, 1.0f, 0.8f, DARKGREEN);
}

// Apres chaque pas : victoire si la cage est cassee, sinon defaite quand
// il n'y a plus de tirs et que la scene s'est calmee (UpdateSettling).
void FSM::GameController::CheckCageAndSettling()
{
    if (m_damage_system.GetBreakCount() > 0)
    {
        OnCageDestroyed();
        return;
    }
    UpdateSettling(kFixedStep, false, AreBodiesSettled());
}

// Vrai si aucun bloc ni projectile ne bouge encore vraiment.
bool FSM::GameController::AreBodiesSettled() const
{
    return !IsAnyMoving(m_block_ids) && !IsAnyMoving(m_projectile_ids);
}

bool FSM::GameController::IsAnyMoving(
    const std::vector<EntityId>& _ids) const
{
    constexpr cyclone::real kSettledSpeed = 0.05f;
    for (const EntityId& id : _ids)
    {
        const GameEntity* entity = m_scene_objects.get(id);
        if (entity != nullptr &&
            entity->body().getVelocity().squareMagnitude() >
                kSettledSpeed * kSettledSpeed)
        {
            return true;
        }
    }
    return false;
}
