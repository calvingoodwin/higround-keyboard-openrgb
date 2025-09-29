# Testing Your Higround OpenRGB Controller

## Phase 1: Device Detection & Basic Setup

### 1.1 Find Your Device Information

First, you need to identify your Higround device's USB identifiers:

#### Windows Method:
```powershell
# Open Device Manager (devmgmt.msc)
# Find your keyboard under "Keyboards" or "Human Interface Devices"
# Right-click -> Properties -> Details -> Hardware IDs
# Look for VID_xxxx and PID_xxxx values

# Or use PowerShell:
Get-WmiObject Win32_PnPEntity | Where-Object {$_.Name -match "Higround"} | Select Name, DeviceID
```

#### Alternative Windows Method:
1. Open Device Manager
2. Find your Higround device
3. Right-click → Properties → Details
4. Select "Hardware Ids" from dropdown
5. Note the VID_XXXX and PID_XXXX values

### 1.2 Verify HID Interface

Check if your device uses HID interface:

```powershell
# Look for HID devices
Get-WmiObject Win32_PnPEntity | Where-Object {$_.PNPClass -eq "HIDClass" -and $_.Name -match "Higround"}
```

### 1.3 Update Template with Real Values

Edit `HigroundControllerDetect.cpp`:
```cpp
// Replace these placeholder values with your actual device IDs:
#define HIGROUND_VID                    0x1234  // Your actual Vendor ID
#define HIGROUND_KEYBOARD_1_PID         0x5678  // Your actual Product ID
```

## Phase 2: Protocol Reverse Engineering

### 2.1 Install USB Analysis Tools

#### Windows Options:
- **USBlyzer** (Commercial, $300): Professional USB analyzer
- **Wireshark + USBPcap** (Free): Open source USB capture
- **HID Monitor** (Free): Simple HID monitoring

#### Free Option Setup (Wireshark):
1. Download and install Wireshark
2. Download and install USBPcap
3. Start Wireshark, select USBPcap interface
4. Filter by your device VID/PID

### 2.2 Capture Communication Patterns

With your device's official software running:

1. **Start USB capture**
2. **Perform these actions in official software:**
   - Change to solid red color
   - Change to solid green color  
   - Change to solid blue color
   - Switch to rainbow mode
   - Adjust brightness (if available)
   - Save settings (if available)
3. **Stop capture and analyze**

### 2.3 Analyze Captured Data

Look for patterns like:
```
Set Red:   [00 01 FF 00 00 ...]
Set Green: [00 01 00 FF 00 ...]  
Set Blue:  [00 01 00 00 FF ...]
```

## Phase 3: Initial Code Testing

### 3.1 Build OpenRGB with Your Controller

```powershell
# Navigate to OpenRGB directory
cd "C:\path\to\OpenRGB"

# Copy your controller
xcopy /E /I "C:\Users\Calvin\Desktop\Higround OpenRGB\HigroundController" "Controllers\HigroundController"

# Edit OpenRGB.pro to add your files:
# SOURCES += Controllers/HigroundController/HigroundController.cpp \
#           Controllers/HigroundController/RGBController_Higround.cpp \
#           Controllers/HigroundController/HigroundControllerDetect.cpp
#
# HEADERS += Controllers/HigroundController/HigroundController.h \
#           Controllers/HigroundController/RGBController_Higround.h

# Build (assuming Qt is installed)
qmake OpenRGB.pro
nmake  # or mingw32-make
```

### 3.2 Test Device Detection

```powershell
# Run OpenRGB (may need admin privileges for USB access)
.\openrgb.exe

# Check console output for detection messages
# Look for lines like:
# "Detecting Higround devices..."
# "Higround device detected at [path]"
```

### 3.3 Verify Device Shows Up

1. Launch OpenRGB
2. Check if your device appears in the device list
3. Verify device information (name, vendor, etc.)
4. Note any error messages in console

## Phase 4: Feature Testing

### 4.1 Test Basic Color Setting

#### Manual Testing:
1. Select your device in OpenRGB
2. Try "Direct" mode
3. Set individual LED colors
4. Verify colors appear on device

#### Automated Test Script:
```powershell
# Create simple test script (test_colors.ps1)
$colors = @("FF0000", "00FF00", "0000FF", "FFFFFF", "000000")

foreach ($color in $colors) {
    Write-Host "Testing color: $color"
    # Use OpenRGB CLI if available
    .\openrgb.exe --device "Higround" --mode "Direct" --color $color
    Start-Sleep 2
}
```

### 4.2 Test Lighting Modes

For each mode in your implementation:

1. **Static Mode:**
   - Set single color
   - Test brightness adjustment
   - Test save functionality

2. **Rainbow Mode:**  
   - Verify animation starts
   - Test speed adjustment
   - Test direction change

3. **Wave Mode:**
   - Test with different colors
   - Verify wave direction
   - Test speed control

4. **Breathing Mode:**
   - Verify fade in/out effect
   - Test with different colors
   - Test speed adjustment

5. **Reactive Mode:**
   - Test key press response
   - Verify fade out timing
   - Test with different colors

### 4.3 Test Edge Cases

- **Rapid mode changes:** Switch modes quickly
- **Invalid parameters:** Try out-of-range values
- **Device reconnection:** Unplug/replug device
- **Multiple instances:** Run multiple OpenRGB instances
- **System suspend/resume:** Test after sleep/wake

## Phase 5: Advanced Testing

### 5.1 Per-Key Testing (if supported)

```cpp
// Test individual key colors
for(int i = 0; i < led_count; i++) {
    SetLED(i, ToRGBColor(255, 0, 0));  // Red
    UpdateLEDs();
    Sleep(100);
    SetLED(i, ToRGBColor(0, 0, 0));    // Off
    UpdateLEDs();
}
```

### 5.2 Performance Testing

- **Rapid updates:** Change colors at high frequency
- **Memory usage:** Monitor for memory leaks
- **CPU usage:** Check performance impact
- **USB bandwidth:** Test update rate limits

### 5.3 Compatibility Testing

Test with:
- Different Windows versions
- Other RGB software running
- Multiple USB devices
- Hub/extension cables
- System under load

## Phase 6: Debugging Common Issues

### 6.1 Device Not Detected

**Check:**
- VID/PID values are correct
- Device is using HID interface
- USB drivers are installed
- Device permissions (admin rights)

**Debug:**
```cpp
// Add debug output to detect function
void DetectHigroundKeyboards(hid_device_info* info, const std::string& name)
{
    printf("Detecting Higround: %s\n", name.c_str());
    printf("Path: %s\n", info->path);
    printf("VID: 0x%04X, PID: 0x%04X\n", info->vendor_id, info->product_id);
    
    hid_device* dev = hid_open_path(info->path);
    if(!dev) {
        printf("Failed to open device!\n");
        return;
    }
    printf("Device opened successfully\n");
    // ... rest of function
}
```

### 6.2 Commands Not Working

**Check:**
- Report size matches device expectation
- Command structure is correct
- Report ID is included/excluded as needed
- Byte order (little/big endian)

**Debug:**
```cpp
void HigroundController::SendCommand(unsigned char* data, int length)
{
    printf("Sending command: ");
    for(int i = 0; i < length; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
    
    int result = hid_write(dev, data, length);
    printf("Write result: %d\n", result);
    
    if(result < 0) {
        printf("Error: %ls\n", hid_error(dev));
    }
}
```

### 6.3 Colors Wrong/Not Appearing

**Check:**
- RGB vs BGR byte order
- Brightness affecting color values
- Device needs specific mode first
- Timing between commands

**Test:**
```cpp
// Test basic colors to verify order
SetColor(255, 0, 0);    // Should be red
SetColor(0, 255, 0);    // Should be green  
SetColor(0, 0, 255);    // Should be blue
```

## Phase 7: Validation Testing

### 7.1 Create Test Suite

```powershell
# PowerShell test script (test_higround.ps1)
param(
    [string]$OpenRGBPath = ".\openrgb.exe",
    [string]$DeviceName = "Higround"
)

Write-Host "Starting Higround device tests..."

# Test 1: Device detection
Write-Host "Test 1: Device Detection"
$output = & $OpenRGBPath --list-devices
if ($output -match $DeviceName) {
    Write-Host "PASS: Device detected" -ForegroundColor Green
} else {
    Write-Host "FAIL: Device not detected" -ForegroundColor Red
    exit 1
}

# Test 2: Basic colors
Write-Host "Test 2: Basic Colors"
$colors = @("FF0000", "00FF00", "0000FF")
foreach ($color in $colors) {
    Write-Host "  Testing color $color..."
    & $OpenRGBPath --device $DeviceName --mode "Direct" --color $color
    Start-Sleep 1
}
Write-Host "PASS: Color tests completed" -ForegroundColor Green

# Test 3: Mode changes  
Write-Host "Test 3: Mode Changes"
$modes = @("Static", "Rainbow", "Wave")
foreach ($mode in $modes) {
    Write-Host "  Testing mode $mode..."
    & $OpenRGBPath --device $DeviceName --mode $mode
    Start-Sleep 2
}
Write-Host "PASS: Mode tests completed" -ForegroundColor Green

Write-Host "All tests completed successfully!" -ForegroundColor Green
```

### 7.2 User Testing

1. **Find beta testers** with same Higround model
2. **Provide test build** and instructions
3. **Collect feedback** on functionality
4. **Fix reported issues**
5. **Document supported features**

## Phase 8: Final Validation

### 8.1 Code Review Checklist

- [ ] All virtual functions implemented
- [ ] Error handling in place
- [ ] Memory management correct
- [ ] Thread safety considered
- [ ] Code follows OpenRGB style
- [ ] Comments and documentation added

### 8.2 Performance Validation

- [ ] No memory leaks detected
- [ ] CPU usage reasonable
- [ ] USB communication efficient
- [ ] No blocking operations in UI thread

### 8.3 Compatibility Validation

- [ ] Works with OpenRGB SDK
- [ ] Compatible with plugins
- [ ] Doesn't interfere with other devices
- [ ] Survives device reconnection

## Troubleshooting Quick Reference

| Issue | Likely Cause | Solution |
|-------|--------------|----------|
| Device not detected | Wrong VID/PID | Check Device Manager |
| Opens but no response | Wrong protocol | Analyze USB traffic |
| Colors wrong | Byte order issue | Try BGR instead of RGB |
| Crashes on update | Buffer overflow | Check array bounds |
| Mode changes don't work | Missing mode implementation | Implement DeviceUpdateMode() |
| Can't save settings | Save not implemented | Implement DeviceSaveMode() |

This comprehensive testing approach will help you identify and fix issues at each stage of development, ensuring your Higround controller works reliably with OpenRGB!