#include "pch.h"
#include "framework.h"
#include "Game.h"
#include "raylib.h"
#include "SoundBank.h"
#include "GameController.h"
#include "scene_renderer.h"

void Game::Run()
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Hello Raylib");
    InitAudioDevice();

    SoundBank sounds;
    sounds.Load();

    FSM::GameController controller;
    controller.SetSoundBank(&sounds);
    controller.Start();

    SceneRenderer renderer;
    RenderLoop(controller, renderer);

    sounds.Unload();
    CloseAudioDevice();
    CloseWindow();
}

void Game::RenderLoop(const FSM::GameController& _controller,
    const SceneRenderer& _renderer)
{
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        _renderer.DrawHUD(_controller);
        EndDrawing();
    }
}