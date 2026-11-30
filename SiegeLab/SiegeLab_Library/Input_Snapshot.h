#ifndef SIEGELAB_LIBRARY_INPUT_SNAPSHOT_H_
#define SIEGELAB_LIBRARY_INPUT_SNAPSHOT_H_

#include <bitset>

struct InputSnapshot
{
    enum Action
    {
        kCameraLeft,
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

    std::bitset<kActionCount> held;     
    std::bitset<kActionCount> pressed;  
    bool  orbit_drag = false;           
    float mouse_delta_x = 0.0f;         
    float mouse_delta_y = 0.0f;         
    float mouse_wheel = 0.0f;          
};

#endif  