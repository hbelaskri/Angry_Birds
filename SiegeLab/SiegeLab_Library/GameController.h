#ifndef SIEGELAB_LIBRARY_GAMECONTROLLER_H_
#define SIEGELAB_LIBRARY_GAMECONTROLLER_H_

#include "GameStateMachine.h"
#include "StartState.h"
#include "PlayingState.h"
#include "GameOverState.h"
#include "SceneObjects.h"
#include "physics_world.h"
#include "cyclone/collide_fine.h"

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

    private:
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

        static constexpr double kMinRestTime = 1.0;
        static constexpr double kMaxSettlingTime = 5.0;
        static constexpr double kFixedStep = 1.0 / 60.0;
    };
}

#endif