#ifndef SIEGELAB_LIBRARY_GAME_H_
#define SIEGELAB_LIBRARY_GAME_H_

namespace FSM
{
    class GameController;
}

class Game
{
public:
    void Run();

private:
    void Draw(const FSM::GameController& _controller) const;
    void DrawStartMenu() const;
    void DrawGameOverMenu(
        const FSM::GameController& _controller) const;
};

#endif