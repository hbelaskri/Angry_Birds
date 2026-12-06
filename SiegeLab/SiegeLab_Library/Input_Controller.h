#ifndef SIEGELAB_LIBRARY_INPUT_CONTROLLER_H_
#define SIEGELAB_LIBRARY_INPUT_CONTROLLER_H_

#include "Input_Snapshot.h"

class InputController
{
public:
	InputSnapshot Capture() const;
};

#endif