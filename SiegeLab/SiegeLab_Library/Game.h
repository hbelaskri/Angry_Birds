#ifndef SIEGELAB_LIBRARY_GAME_H_
#define SIEGELAB_LIBRARY_GAME_H_

namespace FSM
{
	class GameController;
}

class SceneRenderer;

class Game
{
public:
	void Run();
	void RenderLoop(const FSM::GameController& _controller,
		const SceneRenderer& _renderer);
};

#endif