#ifndef SIEGELAB_LIBRARY_PLAYINGSTATE_H_
#define SIEGELAB_LIBRARY_PLAYINGSTATE_H_

#include "IGameState.h"

namespace FSM
{
    class PlayingState : public IGameState
    {
    public:
        void OnEnter(GameController& _context) override;
        void Update(GameController& _context) override;
        void OnExit(GameController& _context) override;
    };
}

#endif