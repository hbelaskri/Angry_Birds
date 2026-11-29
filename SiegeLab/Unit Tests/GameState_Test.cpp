#include "pch.h"
#include "GameStateMachine.h"
#include "IGameState.h"
#include "StartState.h"
#include <string>
#include <vector>
#include "PlayingState.h"
#include "GameOverState.h"
#include "GameController.h"

class ObservedState : public FSM::IGameState
{
public:
    ObservedState(const std::string& _name,
        std::vector<std::string>* _log)
        : m_name(_name), m_log(_log)
    {
    }

    void OnEnter() override
    {
        m_log->push_back(m_name + ".enter");
    }

    void OnExit() override
    {
        m_log->push_back(m_name + ".exit");
    }

private:
    std::string m_name;
    std::vector<std::string>* m_log;
};

TEST(GameState, GS07_EnterExitCalledExactlyOnceInOrder)
{
    std::vector<std::string> log;
    ObservedState start("Start", &log);
    ObservedState playing("Playing", &log);
    ObservedState gameover("GameOver", &log);
    FSM::GameStateMachine machine;

    const std::vector<std::string> expected =
    {
      "Start.enter",
      "Start.exit",
      "Playing.enter",
      "Playing.exit",
      "GameOver.enter",
      "GameOver.exit",
      "Start.enter"
    };

    machine.ChangeState(&start);
    machine.ChangeState(&playing);
    machine.ChangeState(&gameover);
    machine.ChangeState(&start);

    EXPECT_EQ(log, expected);
}
TEST(GameState, GS01_StartToPlaying)
{
    FSM::GameController controller;
    controller.Start();

    ASSERT_NE(dynamic_cast<FSM::StartState*>(
        controller.GetCurrentState()), nullptr);

    controller.OnShotFired();

    EXPECT_NE(dynamic_cast<FSM::StartState*>(
        controller.GetCurrentState()), nullptr);
    EXPECT_EQ(controller.GetRemainingRounds(), 3);

    controller.HandleEnter();

    EXPECT_NE(dynamic_cast<FSM::PlayingState*>(
        controller.GetCurrentState()), nullptr);
    EXPECT_EQ(controller.GetRemainingRounds(), 3);
    EXPECT_EQ(controller.GetRemainingCages(), 1);
}
TEST(GameState, GS02_WinShowsGameOver)
{
    FSM::GameController controller;
    controller.Start();
    controller.HandleEnter();
    controller.OnCageDestroyed();

    auto* state = dynamic_cast<FSM::GameOverState*>(
        controller.GetCurrentState());

    ASSERT_NE(state, nullptr);
    EXPECT_EQ(state->GetResult(), FSM::GameResult::kWin);
    EXPECT_EQ(controller.GetRemainingCages(), 0);
    EXPECT_EQ(controller.GetScore(), 100);

    controller.OnCageDestroyed();

    EXPECT_EQ(controller.GetCurrentState(), state);
    EXPECT_EQ(controller.GetRemainingCages(), 0);
    EXPECT_EQ(controller.GetScore(), 100);

}

TEST(GameState, GS03_LoseWaitsForSettling)
{
    FSM::GameController controller;
    controller.Start();
    controller.HandleEnter();
    controller.OnShotFired();
    controller.OnShotFired();
    controller.OnShotFired();
    ASSERT_EQ(controller.GetRemainingRounds(), 0);

    controller.UpdateSettling(2.0, true, false);
    ASSERT_NE(dynamic_cast<FSM::PlayingState*>(
        controller.GetCurrentState()), nullptr);
    controller.UpdateSettling(0.5, false, true);
    ASSERT_NE(dynamic_cast<FSM::PlayingState*>(
        controller.GetCurrentState()), nullptr);

    controller.UpdateSettling(1.0, false, true);
    auto* state = dynamic_cast<FSM::GameOverState*>(
        controller.GetCurrentState());
    ASSERT_NE(state, nullptr);
    EXPECT_EQ(state->GetResult(), FSM::GameResult::kLose);
}

TEST(GameState, GS09_SettlingTimeoutPreventsSoftlock)
{
    FSM::GameController controller;
    controller.Start();
    controller.HandleEnter();

    controller.OnShotFired();
    controller.OnShotFired();
    controller.OnShotFired();

    ASSERT_EQ(controller.GetRemainingRounds(), 0);

    for (int i = 0; i < 300; ++i)
    {
        controller.UpdateSettling(1.0 / 60.0, false, false);
    }

    auto* state = dynamic_cast<FSM::GameOverState*>(
        controller.GetCurrentState());

    ASSERT_NE(state, nullptr);
    EXPECT_EQ(state->GetResult(), FSM::GameResult::kLose);
}

TEST(GameState, GS05_PlayingOnlyAcceptsFire)
{
    FSM::GameController controller;
    controller.Start();

    EXPECT_FALSE(controller.CanFire());
    controller.OnShotFired();
    EXPECT_EQ(controller.GetRemainingRounds(), 3);

    controller.HandleEnter();

    EXPECT_TRUE(controller.CanFire());
    controller.OnShotFired();
    EXPECT_EQ(controller.GetRemainingRounds(), 2);

    controller.OnCageDestroyed();

    EXPECT_FALSE(controller.CanFire());
    controller.OnShotFired();
    EXPECT_EQ(controller.GetRemainingRounds(), 2);
}

TEST(GameState, GS04_RestartResetsEverything)
{
    FSM::GameController controller;
    controller.Start();
    controller.HandleEnter();
    controller.OnShotFired();
    controller.OnCageDestroyed();

    ASSERT_EQ(controller.GetScore(), 100);

    controller.HandleRestart();

    EXPECT_NE(dynamic_cast<FSM::StartState*>(
        controller.GetCurrentState()), nullptr);

    EXPECT_EQ(controller.GetScore(), 0);
    EXPECT_EQ(controller.GetRemainingRounds(), 3);
    EXPECT_EQ(controller.GetRemainingCages(), 1);

    controller.HandleEnter();

    EXPECT_NE(dynamic_cast<FSM::PlayingState*>(
        controller.GetCurrentState()), nullptr);
}

TEST(GameState, GS08_NoOpTransitionHasNoLifecycleCallbacks)
{
    std::vector<std::string> log;
    ObservedState playing("Playing", &log);
    FSM::GameStateMachine machine;

    machine.ChangeState(&playing);
    log.clear();

    for (int i = 0; i < 3; ++i)
    {
        machine.ChangeState(&playing);
    }

    EXPECT_TRUE(log.empty());
    EXPECT_EQ(machine.GetCurrentState(), &playing);
}