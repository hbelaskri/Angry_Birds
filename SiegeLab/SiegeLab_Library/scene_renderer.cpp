#include "pch.h"
#include "scene_renderer.h"
#include "raylib.h"
#include "SceneObjects.h"

void SceneRenderer::DrawHUD(
    const FSM::GameController& _controller) const
{
    DrawText(TextFormat("Score: %d",
        _controller.GetScore()), 20, 20, 20, BLACK);

    DrawText(TextFormat("Ammo: %d",
        _controller.GetRemainingRounds()), 20, 50, 20, BLACK);

    DrawText(TextFormat("Cages: %d",
        _controller.GetRemainingCages()), 20, 80, 20, BLACK);
}

void SceneRenderer::DrawEntities(
    const SceneObjects& _objects) const
{
    _objects.drawAll();
}