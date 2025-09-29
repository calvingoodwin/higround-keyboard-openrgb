Higround Controller

This repository contains the Higround keyboard controller extracted from the OpenRGB project. It provides the hardware-specific implementation to control Higround RGB keyboards.

Included files:
- `HigroundController.cpp` / `.h` - low-level HID protocol implementation
- `HigroundControllerDetect.cpp` - device detection for Higround keyboards
- `RGBController_Higround.cpp` / `.h` - OpenRGB-style RGB controller wrapper

Build

A minimal CMake configuration is included. If you have the OpenRGB dependencies folder in the parent directory, CMake will try to reuse the bundled `hidapi`.

To build:

```powershell
mkdir build; cd build
cmake ..
cmake --build . --config Release
```

Notes

- This repo intentionally excludes the full OpenRGB application and Qt packages. It focuses only on the device controller for easier iteration and upstream contribution.
