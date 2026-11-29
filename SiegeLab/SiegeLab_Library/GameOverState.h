#pragma once

#ifndef SIEGELAB_LIBRARY_GAMEOVERSTATE_H_
#define SIEGELAB_LIBRARY_GAMEOVERSTATE_H_

#include "IGameState.h"
#include "IAudioCommands.h"

namespace FSM
{
	enum class GameResult
	{
		kWin,
		kLose
	};

	class GameOverState : public IGameState
	{
	public:
		void OnEnter()override;
		void OnExit()override;
		void SetResult(GameResult _result);
		GameResult GetResult() const;
		void SetSoundBank(IAudioCommands* _sounds);

	private:
		GameResult m_result = GameResult::kLose;
		IAudioCommands* m_sounds = nullptr;
	};
}


#endif
