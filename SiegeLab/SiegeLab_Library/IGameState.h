#ifndef SIEGELAB_LIBRARY_IGAMESTATE_H_
#define SIEGELAB_LIBRARY_IGAMESTATE_H_

namespace FSM
{
    class GameController;

    class IGameState
    {
    public:
        virtual ~IGameState() = default;

        virtual void OnEnter(GameController& _context) = 0;
        virtual void Update(GameController& _context) = 0;
        virtual void OnExit(GameController& _context) = 0;
    };
}

#endif