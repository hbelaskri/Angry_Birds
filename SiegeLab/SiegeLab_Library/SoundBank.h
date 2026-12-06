#ifndef SIEGELAB_LIBRARY_SOUNDBANK_H_
#define SIEGELAB_LIBRARY_SOUNDBANK_H_

#include "raylib.h"
#include "IAudioCommands.h"

class SoundBank : public IAudioCommands
{
public:
	void Load();
	void Unload();

	void PlayShot() override;
	void PlayImpact() override;
	void PlayCageBreak() override;
	void PlayWin() override;
	void PlayLose() override;

private:
	Sound m_shot{};
	Sound m_impact{};
	Sound m_cage_break{};
	Sound m_win{};
	Sound m_lose{};
};

#endif