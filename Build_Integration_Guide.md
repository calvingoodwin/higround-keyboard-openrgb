# Building OpenRGB with Custom Controller

## Prerequisites

### Windows
- Visual Studio 2019/2022 with C++ support
- Qt 5.15+ or Qt 6.x
- Git

### Linux  
```bash
# Ubuntu/Debian
sudo apt install build-essential qt5-default qt5-qmake qtbase5-dev-tools libusb-1.0-0-dev libhidapi-dev pkg-config

# Fedora/RHEL
sudo dnf install gcc-c++ qt5-qtbase-devel qt5-linguist libusb1-devel hidapi-devel pkgconfig

# Arch Linux
sudo pacman -S base-devel qt5-base qt5-tools libusb hidapi pkgconf
```

### macOS
```bash
# Install Xcode command line tools
xcode-select --install

# Install Qt via Homebrew
brew install qt hidapi libusb pkg-config
```

## Integration Steps

### 1. Add Controller to Build System

#### For qmake (OpenRGB.pro):
```pro
# Add to SOURCES section:
SOURCES += \
    Controllers/HigroundController/HigroundController.cpp \
    Controllers/HigroundController/RGBController_Higround.cpp \
    Controllers/HigroundController/HigroundControllerDetect.cpp

# Add to HEADERS section:  
HEADERS += \
    Controllers/HigroundController/HigroundController.h \
    Controllers/HigroundController/RGBController_Higround.h
```

#### For CMake (if OpenRGB uses it):
```cmake
# In Controllers/CMakeLists.txt or main CMakeLists.txt:
target_sources(openrgb PRIVATE
    Controllers/HigroundController/HigroundController.cpp
    Controllers/HigroundController/RGBController_Higround.cpp  
    Controllers/HigroundController/HigroundControllerDetect.cpp
)
```

### 2. Copy Your Controller

```bash
# Copy your HigroundController directory to OpenRGB/Controllers/
cp -r HigroundController/ /path/to/OpenRGB/Controllers/
```

### 3. Build OpenRGB

#### Windows (Qt Creator):
1. Open OpenRGB.pro in Qt Creator
2. Configure project for your Qt version
3. Build -> Build All

#### Windows (Command Line):
```cmd
cd /path/to/OpenRGB
qmake OpenRGB.pro
nmake  # or mingw32-make if using MinGW
```

#### Linux:
```bash
cd /path/to/OpenRGB  
qmake OpenRGB.pro
make -j$(nproc)
```

#### macOS:
```bash  
cd /path/to/OpenRGB
qmake OpenRGB.pro  
make -j$(sysctl -n hw.ncpu)
```

## Testing Your Controller

### 1. Run OpenRGB
```bash
# Linux/macOS
sudo ./openrgb  # May need sudo for USB access

# Windows  
openrgb.exe  # Run as administrator if needed
```

### 2. Check Detection
- Look for your device in the device list
- Check console output for detection messages
- Verify device information is correct

### 3. Test Functionality
- Try Direct mode first
- Test color changes
- Try different modes
- Test save functionality if implemented

## Debugging Build Issues

### Common qmake Issues
```bash
# Clean build
make clean
qmake OpenRGB.pro
make

# If Qt not found
export PATH="/usr/lib/x86_64-linux-gnu/qt5/bin:$PATH"  # Linux
export PATH="/usr/local/opt/qt/bin:$PATH"              # macOS

# Specify Qt version explicitly
qmake-qt5 OpenRGB.pro  # Linux
/usr/local/opt/qt/bin/qmake OpenRGB.pro  # macOS
```

### Common Compilation Errors

#### Missing Headers:
```cpp
// Add missing includes to your files:
#include <cstring>      // For memset, memcpy
#include <algorithm>    // For std::min, std::max  
#include <chrono>       // For timing functions
#include <thread>       // For std::this_thread
```

#### Linking Errors:
```bash
# Linux - install missing libraries  
sudo apt install libhidapi-dev libusb-1.0-0-dev

# Make sure hidapi is linked in .pro file:
unix:LIBS += -lhidapi-libusb  # or -lhidapi-hidraw
```

#### USB Permission Issues (Linux):
```bash
# Create udev rule for your device
sudo tee /etc/udev/rules.d/99-higround.rules << EOF
SUBSYSTEM=="usb", ATTR{idVendor}=="1234", ATTR{idProduct}=="5678", MODE="0666"
EOF

sudo udevadm control --reload-rules
sudo udevadm trigger
```

## Advanced Build Configuration

### Static Linking (Windows):
```pro
# In OpenRGB.pro, add:
CONFIG += static
QMAKE_LFLAGS += -static -static-libgcc -static-libstdc++
```

### Debug Build:
```bash
qmake CONFIG+=debug OpenRGB.pro
make
```

### Release with Debug Info:
```bash  
qmake CONFIG+=release CONFIG+=debug_info OpenRGB.pro
make
```

## Cross-Compilation

### Windows on Linux (MXE):
```bash
# Install MXE
git clone https://github.com/mxe/mxe.git
cd mxe
make qt5 -j$(nproc)

# Build OpenRGB
export PATH=/path/to/mxe/usr/bin:$PATH
i686-w64-mingw32.static-qmake OpenRGB.pro
make
```

### AppImage (Linux):
```bash
# After building OpenRGB
wget https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage
chmod +x linuxdeploy-x86_64.AppImage

./linuxdeploy-x86_64.AppImage --appdir AppDir --executable openrgb --desktop-file openrgb.desktop --icon-file openrgb.png --output appimage
```

## Packaging

### Windows Installer:
Use NSIS or WiX to create installer packages.

### Linux Package:
```bash
# Debian package
checkinstall --pkgname=openrgb --pkgversion=0.7 --provides=openrgb make install

# RPM package  
rpmbuild -bb openrgb.spec
```

### macOS Bundle:
```bash
macdeployqt openrgb.app -dmg
```

## Continuous Integration

### GitHub Actions Example:
```yaml
name: Build OpenRGB
on: [push, pull_request]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
    - uses: actions/checkout@v2
    
    - name: Install dependencies
      run: |
        sudo apt update
        sudo apt install qt5-default libhidapi-dev libusb-1.0-0-dev
    
    - name: Build  
      run: |
        qmake OpenRGB.pro
        make -j$(nproc)
    
    - name: Upload artifact
      uses: actions/upload-artifact@v2
      with:
        name: openrgb-linux
        path: openrgb
```

This guide should help you successfully build and test OpenRGB with your custom Higround controller!