#ifndef SIEGELAB_LIBRARY_GAMESTATEMACHINE_H_
#define SIEGELAB_LIBRARY_GAMESTATEMACHINE_H_

#include <array>
#include "IGameState.h"

namespace FSM
{
    enum class GameState
    {
        kStart,
        kPlaying,
        kGameOver,
        kCount
    };

    class GameStateMachine
    {
    public:
        GameStateMachine(IGameState& _start,
            IGameState& _playing,
            IGameState& _game_over);

        void ChangeState(GameState _state, GameController& _context);
        void Update(GameController& _context);
        GameState GetCurrentState() const;

    private:
        std::array<IGameState*, static_cast<int>(GameState::kCount)>
            m_states;

        GameState m_current_state = GameState::kCount;
        bool m_is_transitioning = false;
    };
}

#endif