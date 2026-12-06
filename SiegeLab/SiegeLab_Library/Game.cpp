#include "pch.h"
#include "Game.h"
#include "GameController.h"
#include "SoundBank.h"
#include "raylib.h"
#include <algorithm>

void Game::Run()
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Siege Lab");
    InitAudioDevice();

    // Les sons vivent plus longtemps que le controleur qui les utilise.
    SoundBank sounds;
    sounds.Load();

    FSM::GameController controller;
    controller.SetSoundBank(&sounds);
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

    controller.SetSoundBank(nullptr);
    sounds.Unload();
    CloseAudioDevice();
    CloseWindow();
}
void Game::HandleInput(FSM::GameController& _controller)
{
    // Une seule lecture du clavier et de la souris par image.
    const InputSnapshot input = _controller.CaptureInput();

    if (input.pressed[InputSnapshot::kReset])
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
        (input.pressed[InputSnapshot::kStart] || play_clicked))
    {
        _controller.HandleEnter();
    }

    _controller.HandlePlayingInput(input, GetFrameTime());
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
    const Camera3D camera = _controller.GetCamera();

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

    const Launcher& launcher = _controller.GetLauncher();
    const bool heavy = launcher.GetShotSettings().projectile_kind ==
        ProjectileKind::kHeavy;
    DrawText(TextFormat("AZIMUT: %.0f  ELEVATION: %.0f  VITESSE: %.1f m/s",
        launcher.GetAzimuth(), launcher.GetElevation(),
        launcher.GetSpeed()), 20, 140, 20, WHITE);
    DrawText(heavy ? "PROJECTILE: LOURD (2)" : "PROJECTILE: STANDARD (1)",
        20, 170, 20, WHITE);
    DrawText("Q/D Z/S viser  A/E vitesse  ESPACE tirer  clic droit camera",
        20, 570, 18, LIGHTGRAY);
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