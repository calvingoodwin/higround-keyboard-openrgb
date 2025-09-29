/*---------------------------------------------------------*\
| RGBController_Higround.cpp                                |
|                                                           |
|   RGBController for Higround RGB keyboards                |
|                                                           |
|   Your Name                                    Date       |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

/**------------------------------------------------------------------*\
    @name Higround Keyboard
    @category Keyboard  
    @type USB
    @save :white_check_mark:
    @direct :white_check_mark:
    @effects :white_check_mark:
    @detectors DetectHigroundKeyboards
    @comment Higround RGB keyboard support with per-key lighting
\*------------------------------------------------------------------*/

#include "RGBController_Higround.h"

/*---------------------------------------------------------*\
| Higround mode definitions                                 |
\*---------------------------------------------------------*/
#define HIGROUND_MODE_DIRECT            0x00
#define HIGROUND_MODE_STATIC            0x01
#define HIGROUND_MODE_RAINBOW           0x02
#define HIGROUND_MODE_WAVE              0x03
#define HIGROUND_MODE_BREATHING         0x04
#define HIGROUND_MODE_REACTIVE          0x05

RGBController_Higround::RGBController_Higround(HigroundController* controller_ptr)
{
    controller               = controller_ptr;

    name                     = controller->GetNameString();
    type                     = DEVICE_TYPE_KEYBOARD;
    vendor                   = "Higround";
    description              = "Higround RGB Keyboard";
    location                 = controller->GetDeviceLocation();
    serial                   = controller->GetSerialString();

    /*---------------------------------------------------------*\
    | Define device modes - DIRECT MODE IS CRITICAL            |
    | This enables per-key RGB control for effects             |
    \*---------------------------------------------------------*/
    mode Direct;
    InitializeMode(&Direct, "Direct", HIGROUND_MODE_DIRECT, 
                   MODE_FLAG_HAS_PER_LED_COLOR, MODE_COLORS_PER_LED);
    modes.push_back(Direct);

    mode Static;
    InitializeMode(&Static, "Static", HIGROUND_MODE_STATIC,
                   MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_MANUAL_SAVE,
                   MODE_COLORS_MODE_SPECIFIC);
    Static.brightness_min    = 0;
    Static.brightness_max    = 100;
    Static.brightness        = 50;
    Static.colors_min        = 1;
    Static.colors_max        = 1;
    Static.colors.resize(1);
    modes.push_back(Static);

    mode Rainbow;
    InitializeMode(&Rainbow, "Rainbow", HIGROUND_MODE_RAINBOW,
                   MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_DIRECTION_LR,
                   MODE_COLORS_NONE);
    Rainbow.speed_min        = 1;
    Rainbow.speed_max        = 100;
    Rainbow.speed            = 50;
    Rainbow.brightness_min   = 0;
    Rainbow.brightness_max   = 100;
    Rainbow.brightness       = 50;
    Rainbow.direction        = MODE_DIRECTION_RIGHT;
    modes.push_back(Rainbow);

    mode Wave;
    InitializeMode(&Wave, "Wave", HIGROUND_MODE_WAVE,
                   MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_DIRECTION_LR | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR,
                   MODE_COLORS_MODE_SPECIFIC);
    Wave.speed_min           = 1;
    Wave.speed_max           = 100;
    Wave.speed               = 50;
    Wave.brightness_min      = 0;
    Wave.brightness_max      = 100;
    Wave.brightness          = 50;
    Wave.direction           = MODE_DIRECTION_RIGHT;
    Wave.colors_min          = 1;
    Wave.colors_max          = 3;
    Wave.colors.resize(2);
    modes.push_back(Wave);

    mode Breathing;
    InitializeMode(&Breathing, "Breathing", HIGROUND_MODE_BREATHING,
                   MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR,
                   MODE_COLORS_MODE_SPECIFIC);
    Breathing.speed_min      = 1;
    Breathing.speed_max      = 100;
    Breathing.speed          = 50;
    Breathing.colors_min     = 1;
    Breathing.colors_max     = 2;
    Breathing.colors.resize(1);
    modes.push_back(Breathing);

    mode Reactive;
    InitializeMode(&Reactive, "Reactive", HIGROUND_MODE_REACTIVE,
                   MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR,
                   MODE_COLORS_MODE_SPECIFIC);
    Reactive.speed_min       = 1;
    Reactive.speed_max       = 100;
    Reactive.speed           = 50;
    Reactive.brightness_min  = 0;
    Reactive.brightness_max  = 100;
    Reactive.brightness      = 50;
    Reactive.colors_min      = 1;
    Reactive.colors_max      = 1;
    Reactive.colors.resize(1);
    modes.push_back(Reactive);

    SetupZones();
}

RGBController_Higround::~RGBController_Higround()
{
    delete controller;
}

void RGBController_Higround::InitializeMode(mode* new_mode, std::string mode_name, unsigned int mode_value,
                                           unsigned int mode_flags, unsigned int mode_color_type)
{
    new_mode->name       = mode_name;
    new_mode->value      = mode_value;
    new_mode->flags      = mode_flags;
    new_mode->color_mode = mode_color_type;
}

void RGBController_Higround::SetupZones()
{
    /*---------------------------------------------------------*\
    | Create keyboard zone with per-key LEDs                    |
    | Adjust LED count based on your keyboard layout            |
    \*---------------------------------------------------------*/
    zone keyboard_zone;
    keyboard_zone.name               = "Keyboard";
    keyboard_zone.type               = ZONE_TYPE_MATRIX;
    keyboard_zone.leds_min           = 87;  // Adjust for your keyboard
    keyboard_zone.leds_max           = 87;  // Adjust for your keyboard
    keyboard_zone.leds_count         = 87;  // Adjust for your keyboard
    keyboard_zone.matrix_map         = NULL; // Define if you need matrix mapping

    /*---------------------------------------------------------*\
    | If you need matrix mapping for 2D layout, create it here: |
    | keyboard_zone.matrix_map = new matrix_map_type;           |
    | keyboard_zone.matrix_map->height = 6;                     |
    | keyboard_zone.matrix_map->width = 21;                     |
    | keyboard_zone.matrix_map->map = new unsigned int[126];    |
    | Fill the map with LED indices                             |
    \*---------------------------------------------------------*/

    zones.push_back(keyboard_zone);

    /*---------------------------------------------------------*\
    | Define individual LEDs                                     |
    | Add specific key names if known                            |
    \*---------------------------------------------------------*/
    for(unsigned int i = 0; i < 87; i++)
    {
        led keyboard_led;
        keyboard_led.name = "Key " + std::to_string(i + 1);
        keyboard_led.value = i;
        leds.push_back(keyboard_led);
    }

    /*---------------------------------------------------------*\
    | Optional: Define specific key names                        |
    \*---------------------------------------------------------*/
    // Example key names (adjust based on your keyboard layout):
    // leds[0].name = "Esc";
    // leds[1].name = "F1";
    // leds[2].name = "F2";
    // ... continue for all keys

    SetupColors();
}

void RGBController_Higround::ResizeZone(int /*zone*/, int /*new_size*/)
{
    /*---------------------------------------------------------*\
    | This device does not support resizing zones               |
    \*---------------------------------------------------------*/
}

void RGBController_Higround::DeviceUpdateLEDs()
{
    /*---------------------------------------------------------*\
    | Update all LEDs                                           |
    \*---------------------------------------------------------*/
    if(active_mode == 0) // Direct mode
    {
        /*-------------------------------------------------*\
        | Send individual LED colors                        |
        \*-------------------------------------------------*/
        unsigned char* color_data = new unsigned char[leds.size() * 3];
        
        for(size_t i = 0; i < leds.size(); i++)
        {
            color_data[i * 3 + 0] = RGBGetRValue(colors[i]);
            color_data[i * 3 + 1] = RGBGetGValue(colors[i]);
            color_data[i * 3 + 2] = RGBGetBValue(colors[i]);
        }
        
        controller->SetAllColors(color_data, leds.size());
        delete[] color_data;
    }
    else
    {
        /*-------------------------------------------------*\
        | For other modes, just update mode settings       |
        \*-------------------------------------------------*/
        DeviceUpdateMode();
    }
}

void RGBController_Higround::UpdateZoneLEDs(int zone)
{
    /*---------------------------------------------------------*\
    | Update LEDs in specific zone                              |
    | For keyboards, typically just update all LEDs             |
    \*---------------------------------------------------------*/
    DeviceUpdateLEDs();
}

void RGBController_Higround::UpdateSingleLED(int led)
{
    /*---------------------------------------------------------*\
    | Update single LED                                         |
    | Some devices support this, others require full update     |
    \*---------------------------------------------------------*/
    if(active_mode == 0) // Direct mode only
    {
        unsigned char red = RGBGetRValue(colors[led]);
        unsigned char grn = RGBGetGValue(colors[led]);
        unsigned char blu = RGBGetBValue(colors[led]);
        
        // For simplicity, update all LEDs
        // You could implement single LED update if device supports it
        DeviceUpdateLEDs();
    }
}

void RGBController_Higround::DeviceUpdateMode()
{
    /*---------------------------------------------------------*\
    | Update device mode and settings                           |
    \*---------------------------------------------------------*/
    mode& current_mode = modes[active_mode];
    
    // Set mode
    controller->SetMode(current_mode.value);
    
    // Set mode-specific parameters
    if(current_mode.flags & MODE_FLAG_HAS_BRIGHTNESS)
    {
        controller->SetBrightness(current_mode.brightness);
    }
    
    if(current_mode.flags & MODE_FLAG_HAS_SPEED)
    {
        controller->SetSpeed(current_mode.speed);
    }
    
    // Set colors for mode-specific color modes
    if(current_mode.color_mode == MODE_COLORS_MODE_SPECIFIC && !current_mode.colors.empty())
    {
        unsigned char red = RGBGetRValue(current_mode.colors[0]);
        unsigned char grn = RGBGetGValue(current_mode.colors[0]);
        unsigned char blu = RGBGetBValue(current_mode.colors[0]);
        
        controller->SetColor(red, grn, blu);
    }
}

void RGBController_Higround::DeviceSaveMode()
{
    /*---------------------------------------------------------*\
    | Save current settings to device memory                    |
    \*---------------------------------------------------------*/
    controller->SaveSettings();
}