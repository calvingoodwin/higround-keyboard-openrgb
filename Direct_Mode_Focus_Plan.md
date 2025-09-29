# Protocol Capture Strategy for Direct Mode Support

## 🎯 **Your Specific Goals:**
1. **Enable Direct Mode** - Per-key RGB control for effects
2. **Fix Mode Names** - Replace "Mode Cycle 0" with proper names
3. **Proper Device Detection** - Show as "Higround Keyboard"

## 📊 **What to Capture from Current Working Device:**

Since OpenRGB already controls your device (even if imperfectly), we can reverse engineer the current communication:

### **Step 1: Capture Current OpenRGB Communication**

```powershell
# Install Wireshark with USBPcap first
# Then capture while OpenRGB is controlling your device
```

#### **Test Sequence to Capture:**
1. **Direct Color Setting** (if current controller supports any):
   ```powershell
   # Try setting different colors via OpenRGB CLI
   .\openrgb.exe --device "YourCurrentDeviceName" --color "FF0000"  # Red
   .\openrgb.exe --device "YourCurrentDeviceName" --color "00FF00"  # Green  
   .\openrgb.exe --device "YourCurrentDeviceName" --color "0000FF"  # Blue
   ```

2. **Mode Changes** (capture "Mode Cycle 0" commands):
   ```powershell
   .\openrgb.exe --device "YourCurrentDeviceName" --mode "Mode Cycle 0"
   .\openrgb.exe --device "YourCurrentDeviceName" --mode "Mode Cycle 1"  
   # Try different mode cycle numbers
   ```

3. **Spectrum Cycle** (the one that works):
   ```powershell
   .\openrgb.exe --device "YourCurrentDeviceName" --mode "Spectrum Cycle"
   ```

### **Step 2: Analyze for Direct Mode Pattern**

Look for patterns in the captured USB data:

#### **Expected Pattern for Per-Key RGB:**
```
Per-Key Command Structure (likely):
[Report ID][Command][LED Index][Red][Green][Blue][...]

Or bulk update:
[Report ID][Command][LED Start][R1][G1][B1][R2][G2][B2][...]
```

#### **Mode Command Structure:**
```
Mode Change (likely):
[Report ID][Mode Command][Mode Value][Speed][Brightness][...]
```

## 🔧 **Implementation Priority:**

### **Phase 1: Direct Mode (CRITICAL)**
Focus first on implementing proper Direct mode:

```cpp
void RGBController_Higround::DeviceUpdateLEDs()
{
    if(active_mode == 0) // Direct mode
    {
        // This is the KEY function for effects support
        // Must send individual LED colors to device
        
        for(size_t i = 0; i < leds.size(); i++)
        {
            unsigned char red = RGBGetRValue(colors[i]);
            unsigned char grn = RGBGetGValue(colors[i]);
            unsigned char blu = RGBGetBValue(colors[i]);
            
            // Send per-LED command based on captured protocol
            SendPerLEDColor(i, red, grn, blu);
        }
    }
}
```

### **Phase 2: Proper Mode Names**
Replace generic modes with proper names:

```cpp
// Instead of "Mode Cycle 0", use:
mode Static;
Static.name = "Static";           // Not "Mode Cycle 0"
Static.value = 0;                 // The actual mode value from capture

mode Rainbow;  
Rainbow.name = "Rainbow Wave";    // Not "Mode Cycle 1"
Rainbow.value = 1;

mode Breathing;
Breathing.name = "Breathing";     // Not "Mode Cycle 2"  
Breathing.value = 2;
```

## 🧪 **Quick Testing Strategy:**

### **Test 1: Verify Current Device Name**
```powershell
# Find current device name
.\openrgb.exe --list-devices

# Test current Direct mode capability
.\openrgb.exe --device "[CurrentName]" --mode "Direct" --color "FF0000"
# If this fails or doesn't work properly, that confirms the issue
```

### **Test 2: Identify Working Commands**
```powershell
# Test which modes actually work
.\openrgb.exe --device "[CurrentName]" --mode "Spectrum Cycle"  # Known working

# Try other modes and note which work
.\openrgb.exe --device "[CurrentName]" --mode "Static"
.\openrgb.exe --device "[CurrentName]" --mode "Mode Cycle 0"
```

## 🎯 **Expected Protocol for Apple VID Device:**

Based on Apple VID (0x05AC), your device likely uses:

### **Report Structure:**
```cpp
// Typical Apple HID report
struct HigroundReport {
    uint8_t report_id;      // Usually 0x00
    uint8_t command;        // 0x01 = color, 0x02 = mode, etc.
    uint8_t data[62];       // Payload data
};
```

### **Common Command Types:**
```cpp
#define HIGROUND_CMD_SET_COLOR      0x01    // Single color
#define HIGROUND_CMD_SET_LED        0x02    // Individual LED  
#define HIGROUND_CMD_SET_MODE       0x03    // Mode change
#define HIGROUND_CMD_SET_BRIGHTNESS 0x04    // Brightness
#define HIGROUND_CMD_BULK_LEDS      0x05    // Multiple LEDs
```

## 🚀 **Implementation Workflow:**

### **Step 1: Build Basic Template** (15 min)
```powershell
cd "C:\path\to\OpenRGB"
# Copy updated template with correct VID/PID  
# Build to test detection

qmake OpenRGB.pro
nmake
```

### **Step 2: Test Detection Override** (5 min)
```powershell
# Run and see if it detects as "Higround Keyboard" instead of current name
.\openrgb.exe --list-devices
```

### **Step 3: Capture & Implement Protocol** (1-2 hours)
- Capture current OpenRGB communication
- Implement Direct mode based on patterns
- Test per-key RGB control

### **Step 4: Add Proper Modes** (30 min)
- Replace "Mode Cycle X" with proper mode names
- Add mode-specific parameters (speed, brightness)

## 📋 **Success Criteria:**

✅ **Device shows as "Higround Keyboard"** in OpenRGB list  
✅ **"Direct" mode available** and working  
✅ **Per-key RGB control** works for effects  
✅ **Mode names are descriptive** ("Rainbow Wave" not "Mode Cycle 1")  
✅ **All original functionality preserved** (spectrum cycle still works)  
✅ **Compatible with OpenRGB effects** and plugins

## ⚡ **Quick Start Command:**

```powershell
# Test current limitations
.\openrgb.exe --device "[YourCurrentDeviceName]" --mode "Direct" --color "FF0000"

# If this fails or doesn't set individual keys, that confirms you need the custom controller
```

**What's the current device name showing in your OpenRGB device list?** This will help me give you the exact capture commands to use.

The custom controller will give you proper Direct mode for effects AND fix those generic "Mode Cycle" names!