#ifndef SIEGELAB_LIBRARY_STARTSTATE_H_
#define SIEGELAB_LIBRARY_STARTSTATE_H_

#include "IGameState.h"

namespace FSM
{
    class StartState : public IGameState
    {
    public:
        void OnEnter(GameController& _context) override;
        void Update(GameController& _context) override;
        void OnExit(GameController& _context) override;
    };
}

#endif