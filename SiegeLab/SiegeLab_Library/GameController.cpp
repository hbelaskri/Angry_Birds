#include "pch.h"
#include "GameController.h"
#include "PillarBlock.h"
#include "CubeBlock.h"

FSM::GameController::GameController()
    : m_state_machine(m_start_state, m_playing_state,
        m_game_over_state)
{
    m_ground.direction = cyclone::Vector3(0, 1, 0);
    m_ground.offset = 0;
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
}

void FSM::GameController::RebuildScene()
{
    m_physics_world.ResetCollisionHistory();
    m_scene_objects.clear(m_physics_world);
    m_physics_world.Clear();

    m_scene_objects.createEntity<PillarBlock>();
    m_scene_objects.createEntity<CubeBlock>();

    m_physics_world.RegisterPlane(m_ground);
    m_scene_objects.registerAll(m_physics_world);

    m_remaining_rounds = 3;
    m_remaining_cages = 1;
    m_score = 0;
    m_rest_time = 0.0;
    m_settling_time = 0.0;
    m_game_over_state.SetResult(GameResult::kLose);
}

void FSM::GameController::DrawScene() const
{
    m_scene_objects.drawAll();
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
}