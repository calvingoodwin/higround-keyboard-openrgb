/*---------------------------------------------------------*\
| RGBController_Higround.h                                  |
|                                                           |
|   RGBController for Higround RGB keyboards                |
|                                                           |
|   Your Name                                    Date       |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include "HigroundController.h"
#include "RGBController.h"

class RGBController_Higround : public RGBController
{
public:
    RGBController_Higround(HigroundController* controller_ptr);
    ~RGBController_Higround();

    void        SetupZones();

    void        ResizeZone(int zone, int new_size);

    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);

    void        DeviceUpdateMode();
    void        DeviceSaveMode();

private:
    HigroundController* controller;
    
    void        InitializeMode(mode* new_mode, std::string mode_name, unsigned int mode_value, 
                              unsigned int mode_flags, unsigned int mode_color_type);
};