# Quick Start Testing Checklist

## 🔍 Pre-Testing Setup (5 minutes)

### Step 1: Get Your Device Info
- [ ] Open Device Manager (`Win + X`, then select Device Manager)
- [ ] Find your Higround keyboard (usually under "Keyboards" or "Human Interface Devices")
- [ ] Right-click → Properties → Details → Select "Hardware Ids"
- [ ] Write down: VID_**XXXX** and PID_**XXXX** values

### Step 2: Check Official Software
- [ ] Install/run your Higround's official RGB software
- [ ] Verify it can control your keyboard's lighting
- [ ] Note what features work (colors, modes, brightness, etc.)

## 🛠️ Setup Phase (10 minutes)

### Step 3: Prepare Development Environment
```powershell
# Check if you have Qt installed
qmake --version

# If not installed, download from: https://www.qt.io/download-open-source
```

### Step 4: Update Template with Your Device Info
- [ ] Open `HigroundControllerDetect.cpp`
- [ ] Replace `0x1234` with your VID (e.g., `0x04D9`)
- [ ] Replace `0x5678` with your PID (e.g., `0xA123`)
- [ ] Save the file

## 📊 Protocol Analysis Phase (30-60 minutes)

### Step 5: Install USB Monitoring Tool

#### Option A: Wireshark (Free)
```powershell
# Download from: https://www.wireshark.org/
# Also install USBPcap during Wireshark installation
```

#### Option B: Simple HID Monitor (Free alternative)
- Download any HID monitoring tool
- Much simpler but less detailed than Wireshark

### Step 6: Capture USB Traffic
- [ ] Close official software
- [ ] Start USB capture tool
- [ ] Launch official software
- [ ] Perform these actions **slowly**:
  - [ ] Set solid red color
  - [ ] Set solid blue color  
  - [ ] Change to rainbow mode (if available)
  - [ ] Adjust brightness (if available)
- [ ] Stop capture
- [ ] Save capture file

### Step 7: Analyze Patterns
Look for repeated patterns like:
```
Red:   00 01 FF 00 00 ...
Blue:  00 01 00 00 FF ...
Mode:  00 02 01 ...
```
- [ ] Write down the pattern you see
- [ ] Note the report size (usually 8, 32, or 64 bytes)

## 🔨 Build Phase (15 minutes)

### Step 8: Integrate with OpenRGB
```powershell
# Navigate to your OpenRGB source directory
cd "C:\path\to\OpenRGB"

# Copy controller files
xcopy /E /I "C:\Users\Calvin\Desktop\Higround OpenRGB\HigroundController" "Controllers\HigroundController"
```

### Step 9: Update Build Files
Edit `OpenRGB.pro` and add these lines to the SOURCES section:
```pro
SOURCES += \
    Controllers/HigroundController/HigroundController.cpp \
    Controllers/HigroundController/RGBController_Higround.cpp \
    Controllers/HigroundController/HigroundControllerDetect.cpp
```

Add to HEADERS section:
```pro
HEADERS += \
    Controllers/HigroundController/HigroundController.h \
    Controllers/HigroundController/RGBController_Higround.h
```

### Step 10: Build OpenRGB
```powershell
# Generate Makefile
qmake OpenRGB.pro

# Build (this may take 5-15 minutes)
nmake  # or mingw32-make if using MinGW
```

## 🧪 Initial Testing (10 minutes)

### Step 11: Test Detection
```powershell
# Run OpenRGB (may need admin rights)
.\openrgb.exe

# Check console output for messages like:
# "Detecting Higround devices..."
# "Found device: Higround Keyboard"
```

### Step 12: Basic Functionality Test
- [ ] Launch OpenRGB GUI
- [ ] Look for your device in the device list
- [ ] Click on your device
- [ ] Try "Direct" mode
- [ ] Change a few LED colors manually
- [ ] Does anything light up on your keyboard?

## 🔧 Protocol Implementation (Variable time)

### Step 13: Implement Your Protocol
Based on your USB capture analysis, update these functions in `HigroundController.cpp`:

```cpp
void HigroundController::SetColor(unsigned char red, unsigned char grn, unsigned char blu)
{
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    // Update this based on your captured protocol:
    buffer[0] = 0x00;  // Report ID (adjust if needed)
    buffer[1] = 0x01;  // Command byte (from your analysis)
    buffer[2] = red;   // Red value
    buffer[3] = grn;   // Green value  
    buffer[4] = blu;   // Blue value
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}
```

### Step 14: Test Each Implementation
After each change:
- [ ] Rebuild OpenRGB (`nmake`)
- [ ] Test the function
- [ ] Check if keyboard responds correctly
- [ ] Fix and repeat

## ✅ Validation Testing (20 minutes)

### Step 15: Comprehensive Feature Test
- [ ] **Direct Mode**: Set individual LED colors
- [ ] **Static Mode**: Set single color for all LEDs
- [ ] **Rainbow Mode**: Verify animation works
- [ ] **Brightness**: Test brightness adjustment
- [ ] **Speed**: Test animation speed
- [ ] **Save**: Test settings persistence

### Step 16: Edge Case Testing
- [ ] **Rapid Changes**: Change colors quickly
- [ ] **Device Reconnect**: Unplug and replug keyboard
- [ ] **Mode Switching**: Switch between modes rapidly
- [ ] **Invalid Values**: Try extreme brightness/speed values

## 🐛 Debugging Common Issues

### Issue: Device Not Detected
- [ ] Double-check VID/PID values
- [ ] Try running as administrator
- [ ] Check if device shows up in Device Manager
- [ ] Verify HID interface is correct

### Issue: Colors Don't Work
- [ ] Try BGR order instead of RGB
- [ ] Check report size matches your device
- [ ] Add debug output to see what's being sent
- [ ] Compare with captured USB traffic

### Issue: Modes Don't Work  
- [ ] Implement `DeviceUpdateMode()` function
- [ ] Check mode values match your device
- [ ] Test modes individually

## 📋 Success Criteria

You'll know it's working when:
- [ ] OpenRGB detects your device automatically
- [ ] Direct mode changes individual LED colors
- [ ] At least one animation mode works
- [ ] Device survives reconnection
- [ ] No crashes or errors in console

## 🎯 Quick Test Script

Save this as `quick_test.ps1`:
```powershell
# Quick functionality test
$openrgb = ".\openrgb.exe"
$device = "Higround"

Write-Host "Testing device detection..."
& $openrgb --list-devices

Write-Host "Testing red color..."
& $openrgb --device $device --mode "Direct" --color "FF0000"
Start-Sleep 2

Write-Host "Testing green color..."  
& $openrgb --device $device --mode "Direct" --color "00FF00"
Start-Sleep 2

Write-Host "Testing blue color..."
& $openrgb --device $device --mode "Direct" --color "0000FF"
Start-Sleep 2

Write-Host "Test complete!"
```

Run it with:
```powershell
.\quick_test.ps1
```

## ⏱️ Time Estimates

- **Getting device info**: 5 minutes
- **USB traffic analysis**: 30-60 minutes (first time)
- **Building OpenRGB**: 15 minutes
- **Basic testing**: 10 minutes
- **Protocol implementation**: 1-4 hours (varies greatly)
- **Full validation**: 30 minutes

**Total estimated time**: 2-6 hours for a working implementation

The key is starting simple and building up functionality step by step!