/*---------------------------------------------------------*\
| HigroundController.h                                      |
|                                                           |
|   Driver for Higround RGB keyboards                       |
|                                                           |
|   Your Name                                    Date       |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <hidapi.h>

class HigroundController
{
public:
    HigroundController(hid_device* dev_handle, const char* path, std::string dev_name);
    ~HigroundController();

    std::string GetDeviceLocation();
    std::string GetNameString();
    std::string GetSerialString();

    void InitializeLEDSetup();
    void SetColor(unsigned char red, unsigned char grn, unsigned char blu);
    void SetAllColors(unsigned char* color_data, unsigned int num_leds);
    void SetMode(unsigned char mode);
    void SetBrightness(unsigned char brightness);
    void SetSpeed(unsigned char speed);
    void SaveSettings();

private:
    hid_device* dev;
    std::string location;
    std::string name;
    
    void SendCommand(unsigned char* data, int length);
    bool ReceiveResponse(unsigned char* data, int length);
};