#pragma once

#include "HigroundController.h"

class RGBController_Higround
{
public:
    RGBController_Higround(HigroundController* controller) : controller(controller) {}
    void DeviceUpdateLEDs() { /* forward */ }

    HigroundController* controller;
};
