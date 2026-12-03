#ifndef SIEGELAB_LIBRARY_INPUT_SNAPSHOT_H_
#define SIEGELAB_LIBRARY_INPUT_SNAPSHOT_H_

#include <bitset>

#include "raylib.h"

struct InputSnapshot
{
    enum Action
    {
        kCameraLeft = 0,
        kCameraRight,
        kCameraUp,
        kCameraDown,
        kAimLeft,
        kAimRight,
        kAimUp,
        kAimDown,
        kSpeedDown,
        kSpeedUp,
        kSelectStandard,
        kSelectHeavy,
        kFire,
        kStart,
        kReset,
        kActionCount
    };

    float GetAxis(Action _positive, Action _negative) const
    {
        return (held[_positive] ? 1.0f : 0.0f) - (held[_negative] ? 1.0f : 0.0f);
    }

    std::bitset<kActionCount> held;    
    std::bitset<kActionCount> pressed;  
    bool    orbit_drag = false;        
    Vector2 mouse_delta = { 0.0f, 0.0f };
    float   mouse_wheel = 0.0f;       
};

#endif  