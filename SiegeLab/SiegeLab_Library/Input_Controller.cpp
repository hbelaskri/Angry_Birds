#include "pch.h"

#include "Input_Controller.h"

#include "raylib.h"

namespace
{
    struct KeyBinding
    {
        InputSnapshot::Action action;
        KeyboardKey           key;
    };

    constexpr KeyBinding kKeyBindings[] = {
        { InputSnapshot::kCameraLeft, KEY_LEFT },
        { InputSnapshot::kCameraRight, KEY_RIGHT },
        { InputSnapshot::kCameraUp, KEY_UP },
        { InputSnapshot::kCameraDown, KEY_DOWN },
        { InputSnapshot::kAimLeft, KEY_A },
        { InputSnapshot::kAimRight, KEY_D },
        { InputSnapshot::kAimUp, KEY_W },
        { InputSnapshot::kAimDown, KEY_S },
        { InputSnapshot::kSpeedDown, KEY_Q },
        { InputSnapshot::kSpeedUp, KEY_E },
        { InputSnapshot::kSelectStandard, KEY_ONE },
        { InputSnapshot::kSelectHeavy, KEY_TWO },
        { InputSnapshot::kFire, KEY_SPACE },
        { InputSnapshot::kStart, KEY_ENTER },
        { InputSnapshot::kReset, KEY_R },
    };

    static_assert(sizeof(kKeyBindings) / sizeof(kKeyBindings[0]) ==
        InputSnapshot::kActionCount,
        "Chaque action doit avoir une touche.");

}

InputSnapshot InputController::Capture() const
{
    InputSnapshot snapshot;
    const ::Vector2 mouse_delta = GetMouseDelta();

    snapshot.orbit_drag = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    snapshot.mouse_delta_x = mouse_delta.x;
    snapshot.mouse_delta_y = mouse_delta.y;
    snapshot.mouse_wheel = GetMouseWheelMove();

    for (const KeyBinding& binding : kKeyBindings)
    {
        snapshot.held[binding.action] = IsKeyDown(binding.key);
        snapshot.pressed[binding.action] = IsKeyPressed(binding.key);
    }
    return snapshot;
}