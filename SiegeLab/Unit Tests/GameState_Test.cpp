#include "pch.h"
#include "GameStateMachine.h"
#include "IGameState.h"
#include "GameController.h"
#include <string>
#include <vector>

namespace game_state_tests
{
    class ObservedState : public FSM::IGameState
    {
    public:
        ObservedState(const std::string& _name,
            std::vector<std::string>* _log)
            : m_name(_name), m_log(_log)
        {
        }

        void OnEnter(FSM::GameController&) override
        {
            m_log->push_back(m_name + ".enter");
        }

        void Update(FSM::GameController&) override
        {
        }

        void OnExit(FSM::GameController&) override
        {
            m_log->push_back(m_name + ".exit");
        }

    private:
        std::string m_name;
        std::vector<std::string>* m_log;
    };
}

TEST(GameState, GS01_StartToPlaying)
{
    FSM::GameController controller;
    controller.Start();

    ASSERT_EQ(controller.GetCurrentState(), FSM::GameState::kStart);
    EXPECT_EQ(controller.GetRemainingRounds(), 3);
    EXPECT_EQ(controller.GetRemainingCages(), 1);

    controller.OnShotFired();

    EXPECT_EQ(controller.GetCurrentState(), FSM::GameState::kStart);
    EXPECT_EQ(controller.GetRemainingRounds(), 3);

    controller.HandleEnter();

    EXPECT_EQ(controller.GetCurrentState(), FSM::GameState::kPlaying);
    EXPECT_EQ(controller.GetRemainingRounds(), 3);
    EXPECT_EQ(controller.GetRemainingCages(), 1);
}

TEST(GameState, GS02_WinShowsGameOver)
{
    FSM::GameController controller;
    controller.Start();
    controller.HandleEnter();

    ASSERT_EQ(controller.GetCurrentState(), FSM::GameState::kPlaying);
    ASSERT_EQ(controller.GetRemainingCages(), 1);
    ASSERT_EQ(controller.GetScore(), 0);

    controller.OnCageDestroyed();

    ASSERT_EQ(controller.GetCurrentState(), FSM::GameState::kGameOver);
    EXPECT_EQ(controller.GetResult(), FSM::GameResult::kWin);
    EXPECT_EQ(controller.GetRemainingCages(), 0);
    EXPECT_EQ(controller.GetScore(), 100);

    controller.OnCageDestroyed();

    EXPECT_EQ(controller.GetCurrentState(), FSM::GameState::kGameOver);
    EXPECT_EQ(controller.GetResult(), FSM::GameResult::kWin);
    EXPECT_EQ(controller.GetRemainingCages(), 0);
    EXPECT_EQ(controller.GetScore(), 100);
}

TEST(GameState, GS03_LoseWaitsForSettling)
{
    FSM::GameController controller;
    controller.Start();
    controller.HandleEnter();
    for (int i = 0; i < 3; ++i)
    {
        controller.OnShotFired();
    }

    ASSERT_EQ(controller.GetRemainingRounds(), 0);
    ASSERT_EQ(controller.GetRemainingCages(), 1);

    controller.UpdateSettling(2.0, true, false);
    ASSERT_EQ(controller.GetCurrentState(), FSM::GameState::kPlaying);

    controller.UpdateSettling(0.5, false, true);
    ASSERT_EQ(controller.GetCurrentState(), FSM::GameState::kPlaying);

    controller.UpdateSettling(1.0, false, true);
    EXPECT_EQ(controller.GetCurrentState(), FSM::GameState::kGameOver);
    EXPECT_EQ(controller.GetResult(), FSM::GameResult::kLose);
}

TEST(GameState, GS07_EnterExitCalledExactlyOnceInOrder)
{
    std::vector<std::string> log;
    game_state_tests::ObservedState start("Start", &log);
    game_state_tests::ObservedState playing("Playing", &log);
    game_state_tests::ObservedState game_over("GameOver", &log);
    FSM::GameController controller;
    FSM::GameStateMachine machine(start, playing, game_over);

    const std::vector<std::string> expected =
    {
        "Start.enter", "Start.exit",
        "Playing.enter", "Playing.exit",
        "GameOver.enter", "GameOver.exit",
        "Start.enter"
    };

    machine.ChangeState(FSM::GameState::kStart, controller);
    machine.ChangeState(FSM::GameState::kPlaying, controller);
    machine.ChangeState(FSM::GameState::kGameOver, controller);
    machine.ChangeState(FSM::GameState::kStart, controller);

    EXPECT_EQ(log, expected);
    EXPECT_EQ(machine.GetCurrentState(), FSM::GameState::kStart);
}

TEST(GameState, GS08_NoOpTransitionHasNoLifecycleCallbacks)
{
    std::vector<std::string> log;
    game_state_tests::ObservedState start("Start", &log);
    game_state_tests::ObservedState playing("Playing", &log);
    game_state_tests::ObservedState game_over("GameOver", &log);
    FSM::GameController controller;
    FSM::GameStateMachine machine(start, playing, game_over);

    machine.ChangeState(FSM::GameState::kPlaying, controller);
    log.clear();

    for (int i = 0; i < 3; ++i)
    {
        machine.ChangeState(FSM::GameState::kPlaying, controller);
    }
    for (int i = 0; i < 120; ++i)
    {
        machine.Update(controller);
    }

    EXPECT_TRUE(log.empty());
    EXPECT_EQ(machine.GetCurrentState(), FSM::GameState::kPlaying);
}

TEST(GameState, GS09_SettlingTimeoutPreventsSoftlock)
{
    FSM::GameController controller;
    controller.Start();
    controller.HandleEnter();
    for (int i = 0; i < 3; ++i)
    {
        controller.OnShotFired();
    }

    ASSERT_EQ(controller.GetRemainingRounds(), 0);
    ASSERT_EQ(controller.GetRemainingCages(), 1);

    for (int i = 0; i < 299; ++i)
    {
        controller.UpdateSettling(1.0 / 60.0, false, false);
    }

    ASSERT_EQ(controller.GetCurrentState(), FSM::GameState::kPlaying);
    controller.UpdateSettling(1.0 / 60.0, false, false);

    EXPECT_EQ(controller.GetCurrentState(), FSM::GameState::kGameOver);
    EXPECT_EQ(controller.GetResult(), FSM::GameResult::kLose);
}