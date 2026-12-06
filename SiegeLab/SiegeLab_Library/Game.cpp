#include "pch.h"
#include "Game.h"
#include "GameController.h"
#include "raylib.h"
#include <algorithm>

void Game::Run()
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Siege Lab");

    FSM::GameController controller;
    controller.Start();

    while (!WindowShouldClose())
    {
        HandleInput(controller);
        UpdatePhysics(controller);

        BeginDrawing();
        ClearBackground(BLACK);
        Draw(controller);
        EndDrawing();
    }

    CloseWindow();
}
void Game::HandleInput(FSM::GameController& _controller)
{
    if (IsKeyPressed(KEY_R))
    {
        _controller.HandleRestart();
        m_accumulator = 0.0;
        return;
    }

    const Rectangle play_button{ 275, 260, 250, 65 };
    const bool play_clicked =
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), play_button);

    if (_controller.GetCurrentState() == FSM::GameState::kStart &&
        (IsKeyPressed(KEY_ENTER) || play_clicked))
    {
        _controller.HandleEnter();
    }
}
void Game::UpdatePhysics(FSM::GameController& _controller)
{
    if (_controller.GetCurrentState() != FSM::GameState::kPlaying)
    {
        m_accumulator = 0.0;
        return;
    }

    m_accumulator += std::min<double>(GetFrameTime(), 0.1);

    while (m_accumulator >= kFixedStep)
    {
        _controller.Update();
        m_accumulator -= kFixedStep;
    }
}

void Game::Draw(const FSM::GameController& _controller) const
{
    switch (_controller.GetCurrentState())
    {
    case FSM::GameState::kStart:
        DrawStartMenu();
        break;

    case FSM::GameState::kPlaying:
        DrawPlaying(_controller);
        break;

    case FSM::GameState::kGameOver:
        DrawGameOverMenu(_controller);
        break;

    case FSM::GameState::kCount:
        break;
    }
}

void Game::DrawPlaying(
    const FSM::GameController& _controller) const
{
    Camera3D camera{};
    camera.position = Vector3{ 10.0f, 7.0f, 12.0f };
    camera.target = Vector3{ 0.0f, 1.5f, 0.0f };
    camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    BeginMode3D(camera);
    DrawPlane(Vector3{ 0, 0, 0 }, Vector2{ 30, 30 }, DARKGRAY);
    DrawGrid(30, 1.0f);
    _controller.DrawScene();
    EndMode3D();

    DrawText(TextFormat("SHOTS: %d",
        _controller.GetRemainingRounds()), 20, 20, 20, WHITE);
    DrawText(TextFormat("SCORE: %d",
        _controller.GetScore()), 20, 50, 20, WHITE);
    DrawText(TextFormat("CAGES: %d",
        _controller.GetRemainingCages()), 20, 80, 20, WHITE);
    DrawText("R to restart", 20, 110, 20, WHITE);
}

void Game::DrawStartMenu() const
{
    ClearBackground(SKYBLUE);

    DrawText("ANGRY BIRDS", 180, 150, 60, RED);

    const Rectangle play_button{ 275, 260, 250, 65 };
    const bool hovered = CheckCollisionPointRec(
        GetMousePosition(), play_button);

    DrawRectangleRounded(
        play_button, 0.3f, 10, hovered ? ORANGE : GOLD);

    DrawText("PLAY", 350, 277, 30, BLACK);
    DrawText("Press ENTER to play", 280, 350, 20, DARKBLUE);
    DrawText("ESC to quit", 335, 390, 20, DARKBLUE);
}

void Game::DrawGameOverMenu(
    const FSM::GameController& _controller) const
{
    DrawText(_controller.GetResult() == FSM::GameResult::kWin
        ? "VICTORY!" : "DEFEAT!", 300, 200, 30, WHITE);

    DrawText("R to restart", 300, 260, 20, WHITE);
}