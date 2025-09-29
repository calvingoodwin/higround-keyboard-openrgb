# Protocol Capture for Higround Device
## (Currently detected as "Keychron Gaming Keyboard")

## 🛠️ **Setup USB Capture Tool**

### Option A: Wireshark + USBPcap (Recommended)
```powershell
# Download from: https://www.wireshark.org/
# During installation, make sure to install USBPcap component
```

### Option B: Windows USB ETW Logging (Alternative)
```powershell
# Run as Administrator
logman create trace usb_capture -p Microsoft-Windows-USB-USBPORT -o usb_capture.etl
logman start usb_capture
# ... perform tests ...
logman stop usb_capture
```

## 📊 **Capture Protocol Sequence - UPDATED FOR DIRECT MODE FOCUS**

### **Capture 1: Mode Switch Commands (Firmware Effects)**
1. **Start USB capture**
2. **Test firmware mode switches**:
```powershell
$device = "Keychron Gaming Keyboard"  # Current device name

# Test firmware modes (these likely just send a mode switch command)
.\openrgb.exe --device "$device" --mode "Spectrum Cycle"     # Known working
.\openrgb.exe --device "$device" --mode "Static" --color "FF0000"
.\openrgb.exe --device "$device" --mode "Mode Cycle 0"
.\openrgb.exe --device "$device" --mode "Mode Cycle 1" 
```
3. **Stop capture** → Save as `firmware_modes.pcap`

### **Capture 2: Direct Mode Attempts (CRITICAL)**
1. **Start new capture**
2. **Test what happens when trying Direct mode**:
```powershell
# This might fail, but capture what it attempts to send
.\openrgb.exe --device "$device" --mode "Direct" --color "FF0000"
.\openrgb.exe --device "$device" --mode "Direct" --color "00FF00"
.\openrgb.exe --device "$device" --mode "Direct" --color "0000FF"
```
3. **In OpenRGB GUI**: Try setting individual key colors manually
4. **Stop capture** → Save as `direct_attempts.pcap`

### **Capture 3: Any Per-Key Functionality**
1. **Start new capture**
2. **Try any per-key operations in OpenRGB GUI**:
   - Click on individual keys in the layout
   - Try to set different colors per key
   - Try any "Custom" or "Direct" options
3. **Stop capture** → Save as `per_key_attempts.pcap`

## 🔍 **Analyze Captured Data**

### **In Wireshark:**
```
# Filter for your device
usb.idVendor == 0x05ac && usb.idProduct == 0x024f

# Focus on outgoing data (computer to keyboard)  
usb.endpoint_address.direction == 0

# Look for HID output reports
usb.transfer_type == 0x01
```

### **What to Look For:**

#### **Color Commands:**
```
Red Command:   [XX XX FF 00 00 ...]
Green Command: [XX XX 00 FF 00 ...]  
Blue Command:  [XX XX 00 00 FF ...]
```

#### **Mode Commands:**
```
Spectrum Cycle: [XX XX YY ZZ ...]
Static Mode:    [XX XX AA BB ...]
```

#### **Report Structure:**
- **Report Size**: Usually 8, 32, or 64 bytes
- **Report ID**: First byte (might be 0x00)
- **Command Byte**: Second byte typically
- **Data Pattern**: RGB values, mode values, etc.

## 📝 **Document Findings**

Create `protocol_analysis.txt`:
```
=== HIGROUND PROTOCOL ANALYSIS ===
Current Detection: Keychron Gaming Keyboard
VID: 0x05AC, PID: 0x024F

REPORT STRUCTURE:
- Size: ___ bytes
- Report ID: 0x__ (first byte)
- Command Structure: [ID][CMD][DATA...]

COMMANDS DISCOVERED:
Set Red:     [__ __ __ __ __]
Set Green:   [__ __ __ __ __]  
Set Blue:    [__ __ __ __ __]
Spectrum:    [__ __ __ __ __]
Static:      [__ __ __ __ __]

NOTES:
- RGB order: RGB or BGR?  
- Per-LED support: Yes/No?
- Multi-packet needed: Yes/No?
```

## 🔨 **Build Process**

### **Step 1: Setup Build Environment**
```powershell
# Make sure you have OpenRGB source
cd "C:\path\to\OpenRGB"

# Copy your controller template
xcopy /E /I "C:\Users\Calvin\Desktop\Higround OpenRGB\HigroundController" "Controllers\HigroundController"
```

### **Step 2: Update OpenRGB.pro**
Add these lines to `OpenRGB.pro`:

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

### **Step 3: Implement Protocol**
Based on your capture analysis, update `HigroundController.cpp`:

```cpp
#define HIGROUND_REPORT_SIZE            64  // Adjust based on analysis

void HigroundController::SetColor(unsigned char red, unsigned char grn, unsigned char blu)
{
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    // Update based on captured protocol:
    buffer[0] = 0x__;  // Report ID from analysis
    buffer[1] = 0x__;  // Color command from analysis  
    buffer[2] = red;   // Red (or blue if BGR)
    buffer[3] = grn;   // Green
    buffer[4] = blu;   // Blue (or red if BGR)
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

void HigroundController::SetMode(unsigned char mode)
{
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x__;  // Report ID
    buffer[1] = 0x__;  // Mode command  
    buffer[2] = mode;  // Mode value
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}
```

### **Step 4: Build OpenRGB**
```powershell
# Generate Makefile
qmake OpenRGB.pro

# Build (may take 5-15 minutes)
nmake  # or mingw32-make if using MinGW
```

## 🧪 **Test Implementation**

### **Step 1: Test Detection**
```powershell
# Run OpenRGB
.\openrgb.exe --list-devices

# Should now show "Higround Keyboard" instead of "Keychron Gaming Keyboard"
# Both might appear if running simultaneously
```

### **Step 2: Test Basic Colors**
```powershell
$device = "Higround Keyboard"  # New device name

# Test basic colors
.\openrgb.exe --device "$device" --mode "Direct" --color "FF0000"
.\openrgb.exe --device "$device" --mode "Direct" --color "00FF00"
.\openrgb.exe --device "$device" --mode "Direct" --color "0000FF"
```

### **Step 3: Test Direct Mode (Critical)**
```powershell
# Test per-key functionality
.\openrgb.exe --device "$device" --mode "Direct"
# Then use OpenRGB GUI to set individual key colors
```

## 🎯 **Success Criteria**

✅ **"Higround Keyboard" appears in device list**  
✅ **Direct mode works** (can set individual key colors)  
✅ **Basic colors work** (red, green, blue)  
✅ **Spectrum cycle still works**  
✅ **Mode names are proper** ("Static" not "Mode Cycle 0")

## 🐛 **Common Issues & Fixes**

### **Issue: Colors are wrong**
- Try BGR order instead of RGB in `SetColor()`

### **Issue: No response**  
- Check report size matches captured data
- Verify report ID is correct
- Add timing delays between commands

### **Issue: Direct mode doesn't work**
- Implement `SetAllColors()` for bulk LED updates
- Check if device needs per-LED commands vs bulk updates

## 📋 **Quick Troubleshooting**

```cpp
// Add debug output to see what's being sent:
void HigroundController::SendCommand(unsigned char* data, int length)
{
    printf("Sending: ");
    for(int i = 0; i < 8; i++) {  // Print first 8 bytes
        printf("%02X ", data[i]);
    }
    printf("\n");
    
    hid_write(dev, data, length);
}
```

**Ready to start with the protocol capture?** The key is getting those USB patterns documented so we can implement proper Direct mode support!

Once you have the protocol captured, implementing it should be straightforward with the template structure already in place.