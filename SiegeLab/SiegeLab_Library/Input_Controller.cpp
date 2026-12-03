#include "pch.h"

#include "Input_Controller.h"

#include <iterator>

#include "raylib.h"

namespace
{

   
    constexpr KeyboardKey kKeys[] = {
        KEY_LEFT,   // kCameraLeft
        KEY_RIGHT,  // kCameraRight
        KEY_UP,     // kCameraUp
        KEY_DOWN,   // kCameraDown
        KEY_A,      // kAimLeft
        KEY_D,      // kAimRight
        KEY_W,      // kAimUp
        KEY_S,      // kAimDown
        KEY_Q,      // kSpeedDown
        KEY_E,      // kSpeedUp
        KEY_ONE,    // kSelectStandard
        KEY_TWO,    // kSelectHeavy
        KEY_SPACE,  // kFire
        KEY_ENTER,  // kStart
        KEY_R,      // kReset
    };

    static_assert(std::size(kKeys) == InputSnapshot::kActionCount,
        "Chaque action doit avoir une touche.");

}

InputSnapshot InputController::Capture() const
{
    InputSnapshot snapshot;

    snapshot.orbit_drag = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    snapshot.mouse_delta = GetMouseDelta();
    snapshot.mouse_wheel = GetMouseWheelMove();

    for (int action = 0; action < InputSnapshot::kActionCount; ++action)
    {
        snapshot.held[action] = IsKeyDown(kKeys[action]);
        snapshot.pressed[action] = IsKeyPressed(kKeys[action]);
    }
    return snapshot;
}