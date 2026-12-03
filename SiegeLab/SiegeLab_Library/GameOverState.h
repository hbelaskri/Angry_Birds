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
        void OnEnter(GameController& _context) override;
        void Update(GameController& _context) override;
        void OnExit(GameController& _context) override;

        void SetResult(GameResult _result);
        GameResult GetResult() const;

    private:
        GameResult m_result = GameResult::kLose;
    };
}

#endif