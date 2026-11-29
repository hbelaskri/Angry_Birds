#ifndef SIEGELAB_LIBRARY_IAUDIOCOMMANDS_H_
#define SIEGELAB_LIBRARY_IAUDIOCOMMANDS_H_

class IAudioCommands
{
public:
	virtual ~IAudioCommands() = default;

	virtual void PlayShot() = 0;
	virtual void PlayImpact() = 0;
	virtual void PlayCageBreak() = 0;
	virtual void PlayWin() = 0;
	virtual void PlayLose() = 0;
};

#endif