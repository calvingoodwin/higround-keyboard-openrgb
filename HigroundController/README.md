# Higround OpenRGB Controller Development

This directory contains a complete template for adding Higround device support to OpenRGB.

## Files Overview

- **HigroundController.h/.cpp**: Low-level device communication
- **RGBController_Higround.h/.cpp**: OpenRGB hardware abstraction layer implementation  
- **HigroundControllerDetect.cpp**: Device detection and registration

## Getting Started

### 1. Find Your Device Information

First, you need to identify your Higround device's USB identifiers:

#### On Windows:
```powershell
# Open Device Manager, find your keyboard under "Keyboards" or "Human Interface Devices"
# Right-click -> Properties -> Details -> Hardware Ids
# Look for VID_xxxx and PID_xxxx values
```

#### On Linux:
```bash
lsusb | grep -i higround
# Or list all USB devices and find yours
lsusb
```

### 2. Update Device IDs

Edit `HigroundControllerDetect.cpp` and replace the placeholder values:

```cpp
#define HIGROUND_VID                    0x1234  // Replace with your Vendor ID
#define HIGROUND_KEYBOARD_1_PID         0x5678  // Replace with your Product ID
```

### 3. Reverse Engineer the Protocol

You'll need to understand how your device communicates. Common approaches:

#### USB HID Analysis
- **Windows**: Use tools like USBlyzer, Wireshark with USBPcap
- **Linux**: Use `usbhid-dump` or `wireshark`

#### Find Communication Pattern
1. Monitor USB traffic while using the official software
2. Identify command patterns for:
   - Setting colors
   - Changing modes  
   - Adjusting brightness/speed
   - Saving settings

### 4. Implement Protocol Commands

Update `HigroundController.cpp` methods based on your device's protocol:

- `SetColor()`: Single color for all LEDs
- `SetAllColors()`: Individual LED colors
- `SetMode()`: Lighting effects
- `SetBrightness()`: Brightness control
- `SetSpeed()`: Animation speed
- `SaveSettings()`: Persist to device memory

### 5. Configure Device Layout

In `RGBController_Higround.cpp`, adjust the `SetupZones()` method:

- Set correct LED count for your keyboard
- Define key names if needed
- Create matrix mapping for 2D layouts (optional)

### 6. Testing

1. Build OpenRGB with your controller
2. Connect your device
3. Check if it's detected in OpenRGB
4. Test each mode and feature

## Protocol Reverse Engineering Examples

### Common USB HID Patterns

#### Single Color Command:
```
[Report ID] [Command] [Red] [Green] [Blue] [Padding...]
0x00        0x01      0xFF  0x00    0x00   0x00...
```

#### Mode Change:
```
[Report ID] [Command] [Mode] [Speed] [Brightness] [Padding...]
0x00        0x02      0x03   0x50    0x80        0x00...
```

#### Per-LED Colors (chunked):
```
[Report ID] [Command] [LED Start] [R1] [G1] [B1] [R2] [G2] [B2] ...
0x00        0x03      0x00        0xFF 0x00 0x00 0x00 0xFF 0x00 ...
```

### Analysis Tools Commands

#### Linux usbhid-dump:
```bash
# Monitor specific device
sudo usbhid-dump -d 1234:5678

# Monitor all HID devices
sudo usbhid-dump
```

#### Windows PowerShell (get device info):
```powershell
Get-WmiObject Win32_PnPEntity | Where-Object {$_.Name -match "Higround"} | Select Name, DeviceID
```

## Debugging Tips

1. **Start Simple**: Implement basic color setting first
2. **Use Logging**: Add debug output to track commands
3. **Compare Protocols**: Look at similar keyboard controllers
4. **Test Incrementally**: Add one feature at a time
5. **Check Return Values**: Verify HID communication succeeds

## Common Issues

### Device Not Detected
- Check VID/PID values are correct
- Verify device is in correct HID interface
- Check if device requires specific usage page/usage

### Commands Not Working  
- Verify report size matches device requirements
- Check if device needs report ID (first byte)
- Confirm command structure matches device protocol
- Test with minimal command first

### Color/Mode Issues
- Ensure RGB order is correct (some devices use BGR)
- Check if brightness affects color values
- Verify mode values match device expectations

## Advanced Features

### Matrix Mapping for Keyboards
```cpp
// In SetupZones(), create 2D layout:
matrix_map_type* matrix = new matrix_map_type;
matrix->height = 6;      // Number of rows
matrix->width = 21;      // Number of columns  
matrix->map = new unsigned int[matrix->height * matrix->width];

// Fill matrix with LED indices (0-based, or 0xFFFFFFFF for empty)
// Row 0: Esc, F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12, PrtSc, ScrLk, Pause...
matrix->map[0] = 0;      // Esc key
matrix->map[1] = 1;      // F1 key
// ... continue for all positions

keyboard_zone.matrix_map = matrix;
```

### Multiple Zones
```cpp
// Add separate zones for different keyboard areas
zone function_keys;
function_keys.name = "Function Keys";
function_keys.type = ZONE_TYPE_LINEAR;
// ... configure zone

zones.push_back(function_keys);
```

## Integration with OpenRGB Build System

To integrate with OpenRGB's build system, you need to:

1. **CMake**: Add your source files to the appropriate CMakeLists.txt
2. **qmake**: Add your source files to OpenRGB.pro

### CMake Example:
```cmake
# In Controllers/CMakeLists.txt, add:
target_sources(openrgb PRIVATE
    Controllers/HigroundController/HigroundController.cpp
    Controllers/HigroundController/RGBController_Higround.cpp  
    Controllers/HigroundController/HigroundControllerDetect.cpp
)
```

### qmake Example:
```pro  
# In OpenRGB.pro, add to SOURCES:
SOURCES += \
    Controllers/HigroundController/HigroundController.cpp \
    Controllers/HigroundController/RGBController_Higround.cpp \
    Controllers/HigroundController/HigroundControllerDetect.cpp

# Add to HEADERS:
HEADERS += \
    Controllers/HigroundController/HigroundController.h \
    Controllers/HigroundController/RGBController_Higround.h
```

## Contributing Back

Once your controller is working:

1. Test thoroughly with your device(s)
2. Clean up code and add comments
3. Follow OpenRGB coding standards
4. Submit a pull request to the OpenRGB project
5. Include documentation about supported devices

This helps other users with the same devices and contributes to the open-source ecosystem!