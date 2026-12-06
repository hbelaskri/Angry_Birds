#ifndef SIEGELAB_LIBRARY_GAMECONTROLLER_H_
#define SIEGELAB_LIBRARY_GAMECONTROLLER_H_

#include "GameStateMachine.h"
#include "StartState.h"
#include "PlayingState.h"
#include "GameOverState.h"
#include "SceneObjects.h"
#include "physics_world.h"
#include "cyclone/collide_fine.h"

#include <vector>

#include "AudioFeedback.h"
#include "CageBlock.h"
#include "Camera_Manager.h"
#include "DamageSystem.h"
#include "EntityId.h"
#include "IAudioCommands.h"
#include "Input_Controller.h"
#include "Input_Snapshot.h"
#include "Launcher.h"
#include "Obstacle_Snapshot.h"
#include "Orbit_Camera.h"
#include "Shot_Settings.h"
#include "Trajectory_Predictor.h"

namespace FSM
{
    class GameController
    {
    public:
        GameController();
        ~GameController();

        void Start();
        void Update();
        void UpdatePlaying();
        void RebuildScene();
        void DrawScene() const;

        void HandleEnter();
        void HandleRestart();

        GameState GetCurrentState() const;
        GameResult GetResult() const;

        void OnCageDestroyed();
        int GetRemainingCages() const;
        int GetScore() const;
        int GetRemainingRounds() const;

        void UpdateSettling(double _dt, bool _projectile_active,
            bool _bodies_settled);

        bool CanFire() const;
        void OnShotFired();

        // Entrees : lues une seule fois par image, puis partagees.
        InputSnapshot CaptureInput() const;
        void HandlePlayingInput(const InputSnapshot& _input, float _dt);

        // Sons : la banque de sons est chargee et possedee par Game.
        void SetSoundBank(IAudioCommands* _sounds);

        Camera3D GetCamera() const;
        const Launcher& GetLauncher() const;

    private:
        static OrbitSettings MakeOrbitSettings();
        void FireProjectile(const ShotSettings& _shot);
        void UpdateAimPreview();
        std::vector<ObstacleSnapshot> ReadObstacleSnapshots() const;
        void DrawLauncher() const;
        void CheckCageAndSettling();
        bool AreBodiesSettled() const;
        bool IsAnyMoving(const std::vector<EntityId>& _ids) const;

        StartState m_start_state;
        PlayingState m_playing_state;
        GameOverState m_game_over_state;
        GameStateMachine m_state_machine;

        cyclone::CollisionPlane m_ground{};
        SceneObjects m_scene_objects;
        physics::PhysicsWorld m_physics_world;

        int m_remaining_cages = 1;
        int m_score = 0;
        int m_remaining_rounds = 3;

        double m_rest_time = 0.0;
        double m_settling_time = 0.0;

        // Partie joueur : entrees, camera, lanceur, apercu du tir.
        InputController m_input;
        OrbitCamera m_orbit_camera;
        CameraManager m_camera_manager;
        Launcher m_launcher;
        TrajectoryPredictor m_predictor;
        TrajectoryResult m_aim_preview;
        std::vector<EntityId> m_block_ids;
        std::vector<EntityId> m_projectile_ids;

        // Cage : casse la cage sur un impact assez fort (M8 / M9).
        DamageSystem m_damage_system;

        // Sons (M11). Pointeur non possedant, nullptr = pas de son.
        IAudioCommands* m_sounds = nullptr;
        AudioFeedback m_audio_feedback;

        static constexpr double kMinRestTime = 1.0;
        static constexpr double kMaxSettlingTime = 5.0;
        static constexpr double kFixedStep = 1.0 / 60.0;
    };
}

#endif