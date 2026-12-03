#include "pch.h"
#include "Game.h"
#include "GameController.h"
#include "raylib.h"

void Game::Run()
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Siege Lab");

    FSM::GameController controller;
    controller.Start();

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_ENTER))
            controller.HandleEnter();

        if (IsKeyPressed(KEY_R) &&
            controller.GetCurrentState() != FSM::GameState::kStart)
            controller.HandleRestart();
        else if (IsKeyPressed(KEY_SPACE))
            controller.OnShotFired();

        controller.Update();

        BeginDrawing();
        ClearBackground(BLACK);
        Draw(controller);
        EndDrawing();
    }

    CloseWindow();
}

void Game::Draw(const FSM::GameController& _controller) const
{
    switch (_controller.GetCurrentState())
    {
    case FSM::GameState::kStart:
        DrawStartMenu();
        break;

    case FSM::GameState::kPlaying:
        DrawText(TextFormat("SHOTS: %d",
            _controller.GetRemainingRounds()), 20, 20, 20, WHITE);
        break;

    case FSM::GameState::kGameOver:
        DrawGameOverMenu(_controller);
        break;

    case FSM::GameState::kCount:
        break;
    }
}

void Game::DrawStartMenu() const
{
    DrawText("SIEGE LAB", 300, 200, 30, WHITE);
    DrawText("Press ENTER", 300, 260, 20, WHITE);
}

void Game::DrawGameOverMenu(
    const FSM::GameController& _controller) const
{
    DrawText(_controller.GetResult() == FSM::GameResult::kWin
        ? "VICTORY!" : "DEFEAT!", 300, 200, 30, WHITE);

    DrawText("R to restart", 300, 260, 20, WHITE);
}