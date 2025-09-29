/*---------------------------------------------------------*\
| HigroundControllerDetect.cpp                              |
|                                                           |
|   Detector for Higround RGB keyboards                     |
|                                                           |
|   Your Name                                    Date       |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "Detector.h"
#include "HigroundController.h"
#include "RGBController_Higround.h"
#include <hidapi.h>

/*---------------------------------------------------------*\
| Higround vendor and product IDs                          |
| Using Apple VID - device likely uses Apple-compatible    |
| chipset or firmware                                       |
\*---------------------------------------------------------*/
#define HIGROUND_VID                    0x05AC  // Apple Inc. Vendor ID
#define HIGROUND_KEYBOARD_1_PID         0x024F  // Higround keyboard Product ID

void DetectHigroundKeyboards(hid_device_info* info, const std::string& name)
{
    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        HigroundController*     controller     = new HigroundController(dev, info->path, name);
        RGBController_Higround* rgb_controller = new RGBController_Higround(controller);

        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

/*---------------------------------------------------------*\
| Register HID detectors for Higround keyboard             |
| Note: Uses Apple VID with specific interface and usage   |
\*---------------------------------------------------------*/
REGISTER_HID_DETECTOR_IPU("Higround Keyboard", DetectHigroundKeyboards, HIGROUND_VID, HIGROUND_KEYBOARD_1_PID, 1, 0xFF00, 1);

/*---------------------------------------------------------*\
| Alternative detector patterns:                            |
|                                                           |
| Basic HID detector:                                       |
| REGISTER_HID_DETECTOR("Device Name", DetectFunction,     |
|                       VID, PID);                         |
|                                                           |
| HID detector with interface/usage:                       |
| REGISTER_HID_DETECTOR_IPU("Device Name", DetectFunction, |
|                           VID, PID, interface,           |
|                           usage_page, usage);            |
|                                                           |
| HID detector with interface only:                        |
| REGISTER_HID_DETECTOR_I("Device Name", DetectFunction,   |
|                         VID, PID, interface);            |
|                                                           |
| For I2C devices:                                         |
| REGISTER_I2C_DETECTOR("Device Name", DetectFunction);    |
|                                                           |
| For dynamic detection:                                    |
| REGISTER_DYNAMIC_DETECTOR("Device Name", DetectFunction);|
\*---------------------------------------------------------*/