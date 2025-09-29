# OpenRGB Hardware Abstraction Layer - Custom Device Guide

## Overview

OpenRGB provides a flexible hardware abstraction layer (HAL) that allows C++ developers to add support for custom RGB devices. The HAL follows a layered architecture:

1. **Hardware Controller Layer**: Communicates directly with the device (USB HID, I2C, Serial, etc.)
2. **RGBController Layer**: Provides the standardized OpenRGB interface
3. **Detection Layer**: Automatically detects and registers devices

## Architecture Components

### 1. Device Controller Class
- Handles low-level communication with the hardware
- Implements device-specific protocols
- Manages connection/disconnection

### 2. RGBController Class
- Inherits from the base `RGBController` class
- Translates OpenRGB commands to device-specific commands
- Defines zones, LEDs, and modes

### 3. Detection Function
- Automatically detects compatible devices
- Creates controller instances
- Registers devices with ResourceManager

## Required Files Structure

For each new device, you need these files in `Controllers/[DeviceName]Controller/`:

```
DeviceNameController.h          // Hardware controller header
DeviceNameController.cpp        // Hardware controller implementation
RGBController_DeviceName.h      // RGBController header
RGBController_DeviceName.cpp    // RGBController implementation
DeviceNameControllerDetect.cpp  // Device detection and registration
```

## Step-by-Step Implementation Guide

### Step 1: Create Hardware Controller

The hardware controller handles direct communication with your device:

```cpp
// HigroundController.h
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
    
    void SetColor(unsigned char red, unsigned char grn, unsigned char blu);
    void SetMode(unsigned char mode);
    void SetBrightness(unsigned char brightness);

private:
    hid_device* dev;
    std::string location;
    std::string name;
};
```

### Step 2: Implement RGBController

The RGBController provides the OpenRGB interface:

```cpp
// RGBController_Higround.h
#pragma once
#include "HigroundController.h"
#include "RGBController.h"

class RGBController_Higround : public RGBController
{
public:
    RGBController_Higround(HigroundController* controller_ptr);
    ~RGBController_Higround();

    void SetupZones();
    void ResizeZone(int zone, int new_size);
    void DeviceUpdateLEDs();
    void UpdateZoneLEDs(int zone);
    void UpdateSingleLED(int led);
    void DeviceUpdateMode();
    void DeviceSaveMode();

private:
    HigroundController* controller;
};
```

### Step 3: Define Device Zones and LEDs

In the RGBController implementation, define your device's lighting layout:

```cpp
void RGBController_Higround::SetupZones()
{
    // Example: Keyboard with multiple zones
    
    // Main keyboard zone
    zone main_zone;
    main_zone.name          = "Keyboard";
    main_zone.type          = ZONE_TYPE_LINEAR;
    main_zone.leds_min      = 87;
    main_zone.leds_max      = 87;
    main_zone.leds_count    = 87;
    main_zone.matrix_map    = NULL;
    zones.push_back(main_zone);

    // Individual LEDs
    for(int i = 0; i < 87; i++)
    {
        led keyboard_led;
        keyboard_led.name = "Key " + std::to_string(i);
        leds.push_back(keyboard_led);
    }

    SetupColors();
}
```

### Step 4: Implement Device Detection

Create a detector to automatically find and register your device:

```cpp
// HigroundControllerDetect.cpp
#include "Detector.h"
#include "HigroundController.h"
#include "RGBController_Higround.h"

#define HIGROUND_VID    0x1234  // Your vendor ID
#define HIGROUND_PID    0x5678  // Your product ID

void DetectHigroundControllers(hid_device_info* info, const std::string& name)
{
    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        HigroundController*     controller     = new HigroundController(dev, info->path, name);
        RGBController_Higround* rgb_controller = new RGBController_Higround(controller);

        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

REGISTER_HID_DETECTOR("Higround Keyboard", DetectHigroundControllers, HIGROUND_VID, HIGROUND_PID);
```

## Key Concepts

### Device Types
Choose the appropriate device type:
- `DEVICE_TYPE_KEYBOARD`
- `DEVICE_TYPE_MOUSE` 
- `DEVICE_TYPE_MOUSEMAT`
- `DEVICE_TYPE_HEADSET`
- `DEVICE_TYPE_GAMEPAD`
- `DEVICE_TYPE_ACCESSORY`
- etc.

### Zone Types
- `ZONE_TYPE_SINGLE`: Single LED
- `ZONE_TYPE_LINEAR`: Strip of LEDs
- `ZONE_TYPE_MATRIX`: 2D grid of LEDs

### Mode Flags
Define what features your modes support:
- `MODE_FLAG_HAS_PER_LED_COLOR`: Individual LED colors
- `MODE_FLAG_HAS_MODE_SPECIFIC_COLOR`: Mode uses specific colors
- `MODE_FLAG_HAS_SPEED`: Adjustable speed
- `MODE_FLAG_HAS_BRIGHTNESS`: Adjustable brightness
- `MODE_FLAG_HAS_DIRECTION_LR`: Left/Right direction
- `MODE_FLAG_MANUAL_SAVE`: Manual save support

### Communication Protocols
OpenRGB supports various protocols:
- **USB HID**: Most common for keyboards/mice (`hidapi`)
- **I2C/SMBus**: For motherboard/RAM devices
- **Serial**: For Arduino-based devices  
- **Network**: For WiFi-enabled devices

## Example: Complete Minimal Implementation

Here's a complete minimal example for a simple USB HID RGB device:

### HigroundController.cpp
```cpp
#include "HigroundController.h"

HigroundController::HigroundController(hid_device* dev_handle, const char* path, std::string dev_name)
{
    dev = dev_handle;
    location = path;
    name = dev_name;
}

HigroundController::~HigroundController()
{
    hid_close(dev);
}

std::string HigroundController::GetDeviceLocation()
{
    return location;
}

std::string HigroundController::GetNameString()
{
    return name;
}

std::string HigroundController::GetSerialString()
{
    wchar_t serial[256];
    hid_get_serial_number_string(dev, serial, 256);
    std::wstring wserial = serial;
    return std::string(wserial.begin(), wserial.end());
}

void HigroundController::SetColor(unsigned char red, unsigned char grn, unsigned char blu)
{
    unsigned char buffer[8] = {0x00, 0x01, red, grn, blu, 0x00, 0x00, 0x00};
    hid_write(dev, buffer, 8);
}
```

### RGBController_Higround.cpp
```cpp
#include "RGBController_Higround.h"

RGBController_Higround::RGBController_Higround(HigroundController* controller_ptr)
{
    controller = controller_ptr;
    
    name = controller->GetNameString();
    type = DEVICE_TYPE_KEYBOARD;
    vendor = "Higround";
    description = "Higround RGB Keyboard";
    location = controller->GetDeviceLocation();
    serial = controller->GetSerialString();

    // Define modes
    mode Direct;
    Direct.name = "Direct";
    Direct.value = 0;
    Direct.flags = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    SetupZones();
}

void RGBController_Higround::SetupZones()
{
    zone keyboard_zone;
    keyboard_zone.name = "Keyboard";
    keyboard_zone.type = ZONE_TYPE_SINGLE;
    keyboard_zone.leds_min = 1;
    keyboard_zone.leds_max = 1;
    keyboard_zone.leds_count = 1;
    keyboard_zone.matrix_map = NULL;
    zones.push_back(keyboard_zone);

    led keyboard_led;
    keyboard_led.name = "Keyboard";
    leds.push_back(keyboard_led);

    SetupColors();
}

void RGBController_Higround::DeviceUpdateLEDs()
{
    unsigned char red = RGBGetRValue(colors[0]);
    unsigned char grn = RGBGetGValue(colors[0]);
    unsigned char blu = RGBGetBValue(colors[0]);
    
    controller->SetColor(red, grn, blu);
}

void RGBController_Higround::UpdateZoneLEDs(int zone)
{
    DeviceUpdateLEDs();
}

void RGBController_Higround::UpdateSingleLED(int led)
{
    DeviceUpdateLEDs();
}

void RGBController_Higround::DeviceUpdateMode()
{
    DeviceUpdateLEDs();
}

void RGBController_Higround::DeviceSaveMode()
{
    // Implement if device supports saving
}

void RGBController_Higround::ResizeZone(int zone, int new_size)
{
    // Implement if device supports resizable zones
}
```

## Building and Testing

1. Add your controller directory to the Controllers folder
2. Add the source files to the CMake or qmake build system
3. Build OpenRGB with your new controller
4. Test with your device connected

## Advanced Features

### Matrix Maps
For 2D layouts like keyboards:
```cpp
// Create a matrix map for keyboard layout
matrix_map_type* matrix = new matrix_map_type;
matrix->height = 6;
matrix->width = 21;
matrix->map = new unsigned int[matrix->height * matrix->width];
// Fill matrix->map with LED indices
```

### Multiple Zones
```cpp
// Add multiple zones for different device areas
zone wasd_zone;
wasd_zone.name = "WASD Keys";
// Configure zone...
zones.push_back(wasd_zone);

zone function_zone;  
function_zone.name = "Function Keys";
// Configure zone...
zones.push_back(function_zone);
```

### Advanced Modes
```cpp
mode Rainbow;
Rainbow.name = "Rainbow";
Rainbow.value = 1;
Rainbow.flags = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS;
Rainbow.color_mode = MODE_COLORS_NONE;
Rainbow.speed_min = 1;
Rainbow.speed_max = 255;
Rainbow.brightness_min = 0;
Rainbow.brightness_max = 255;
modes.push_back(Rainbow);
```

## Tips and Best Practices

1. **Start Simple**: Begin with basic direct mode, add features incrementally
2. **Follow Conventions**: Use existing controllers as templates
3. **Error Handling**: Always check device communication errors
4. **Memory Management**: Clean up resources in destructors
5. **Documentation**: Comment your protocol implementation
6. **Testing**: Test with multiple devices and scenarios

## Getting Device Information

To reverse engineer your device protocol:

### USB HID Devices
```bash
# Linux
sudo usbhid-dump -d [vendor_id]:[product_id]

# Windows - Use USBlyzer or similar tools
```

### Finding Vendor/Product IDs
```bash
# Linux
lsusb

# Windows
Get-WmiObject Win32_PnPEntity | Where-Object {$_.Name -match "HID"}
```

This guide provides the foundation for adding any RGB device to OpenRGB's hardware abstraction layer. The modular design makes it straightforward to support new devices while maintaining consistency across the ecosystem.