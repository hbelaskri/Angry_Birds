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
    void HandleInput(FSM::GameController& _controller);
    void UpdatePhysics(FSM::GameController& _controller);
    void Draw(const FSM::GameController& _controller) const;
    void DrawPlaying(const FSM::GameController& _controller) const;
    void DrawStartMenu() const;
    void DrawGameOverMenu(
        const FSM::GameController& _controller) const;

    double m_accumulator = 0.0;

    static constexpr double kFixedStep = 1.0 / 60.0;
};

#endif