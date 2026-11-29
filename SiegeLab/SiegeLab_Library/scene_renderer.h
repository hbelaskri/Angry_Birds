#ifndef SIEGELAB_LIBRARY_SCENE_RENDERER_H_
#define SIEGELAB_LIBRARY_SCENE_RENDERER_H_

#include "GameController.h"

class SceneObjects;

class SceneRenderer
{
public:
	void DrawHUD(const FSM::GameController& _controller) const;
	void DrawEntities(const SceneObjects& _objects) const;
};

#endif