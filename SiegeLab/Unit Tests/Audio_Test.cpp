#include "pch.h"
#include "IAudioCommands.h"
#include "GameController.h"

class ObservedSoundBank : public IAudioCommands
{
public:
    void PlayShot() override
    {
        ++m_shot_count;
    }

    int GetShotCount() const
    {
        return m_shot_count;
    }
    void PlayImpact() override {}
    void PlayCageBreak() override {}
    void PlayLose() override {}

    void PlayWin() override
    {
        ++m_win_count;
    }

    int GetWinCount() const
    {
        return m_win_count;
    }

private:
    int m_win_count = 0;
    int m_shot_count = 0;
};

TEST(Audio, AU03_GameOverSoundOnEntryOnly)
{
    ObservedSoundBank sounds;
    FSM::GameController controller;
    controller.SetSoundBank(&sounds);

    controller.Start();
    controller.HandleEnter();
    controller.OnCageDestroyed();

    EXPECT_EQ(sounds.GetWinCount(), 1);

    for (int i = 0; i < 120; ++i)
    {
        controller.UpdateSettling(1.0 / 60.0, false, true);
    }

    EXPECT_EQ(sounds.GetWinCount(), 1);
}

TEST(Audio, AU01_ShotSoundIsTriggeredOnce)
{
    ObservedSoundBank sounds;
    FSM::GameController controller;
    controller.SetSoundBank(&sounds);

    controller.Start();
    controller.OnShotFired();

    EXPECT_EQ(sounds.GetShotCount(), 0);

    controller.HandleEnter();
    controller.OnShotFired();

    EXPECT_EQ(sounds.GetShotCount(), 1);

    controller.OnCageDestroyed();
    controller.OnShotFired();

    EXPECT_EQ(sounds.GetShotCount(), 1);
}