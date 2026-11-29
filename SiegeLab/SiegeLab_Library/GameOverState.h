#pragma once

#ifndef SIEGELAB_LIBRARY_GAMEOVERSTATE_H_
#define SIEGELAB_LIBRARY_GAMEOVERSTATE_H_

#include "IGameState.h"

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

	private:
		GameResult m_result = GameResult::kLose;
	};
}


#endif
