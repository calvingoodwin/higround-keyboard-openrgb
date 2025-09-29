# Direct Mode Protocol Discovery Plan

## 🎯 **The Real Challenge:**
Your device likely has TWO types of commands:
1. **Firmware Mode Commands** - "Switch to spectrum cycle mode" (what currently works)
2. **Direct RGB Commands** - "Set key X to color Y" (what we need to find/implement)

## 🔍 **Protocol Discovery Strategy:**

### **Hypothesis: Your Device Supports Both Modes**
Most RGB keyboards support:
- **Hardware modes** (built-in effects in firmware)
- **Software control** (direct RGB data from host)

The Keychron controller only implements the firmware modes, not the direct control.

## 📊 **What We're Looking For:**

### **Firmware Mode Command (Spectrum Cycle):**
```
Expected pattern: [Report ID][Mode Command][Mode Value]
Example: [00][02][01] = "Switch to spectrum cycle"
```

### **Direct RGB Command (What we need to find):**
```
Expected patterns:
Single LED:  [00][01][LED Index][R][G][B]
All LEDs:    [00][03][R1][G1][B1][R2][G2][B2]...
Bulk update: [00][04][Start LED][Count][RGB data...]
```

## 🧪 **Discovery Methods:**

### **Method 1: Analyze Official Software**
If you have the official Higround software:
1. **Capture USB traffic** while using official software
2. **Set individual key colors** in official software  
3. **Compare patterns** with OpenRGB capture

### **Method 2: Protocol Reverse Engineering**
Look for unused commands in the USB capture:
1. **Firmware modes use simple commands** (small packets)
2. **Direct RGB modes need larger data** (RGB values for each key)
3. **Look for patterns** that include RGB color values

### **Method 3: Command Brute Force (Advanced)**
Test different command structures:
```cpp
// Try different command bytes for direct RGB
void TestDirectCommands() 
{
    unsigned char commands[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x10, 0x20};
    
    for(int cmd = 0; cmd < sizeof(commands); cmd++) {
        unsigned char buffer[64] = {0};
        buffer[0] = 0x00;        // Report ID
        buffer[1] = commands[cmd]; // Command to test
        buffer[2] = 0;           // LED index or start
        buffer[3] = 255;         // Red
        buffer[4] = 0;           // Green  
        buffer[5] = 0;           // Blue
        
        SendCommand(buffer, 64);
        Sleep(100);
    }
}
```

## 🎯 **Implementation Plan:**

### **Phase 1: Capture Current Functionality**
1. **Capture spectrum cycle command** (working mode switch)
2. **Try Direct mode in current controller** (capture failures too)
3. **Document command structure** for working modes

### **Phase 2: Find Direct RGB Commands**  
1. **Analyze official software** (if available)
2. **Test different command variations**
3. **Look for RGB data patterns** in other similar devices

### **Phase 3: Implement Custom Controller**
1. **Copy working mode switch commands** from Keychron controller
2. **Add proper Direct mode implementation** with per-key RGB
3. **Test effects compatibility**

## 🔧 **Expected Implementation:**

### **Mode Switch Commands (Copy from Keychron):**
```cpp
void HigroundController::SetMode(unsigned char mode)
{
    unsigned char buffer[64];
    memset(buffer, 0x00, sizeof(buffer));
    
    // Copy pattern from working Keychron controller
    buffer[0] = 0x00;  // Report ID (from capture)
    buffer[1] = 0x02;  // Mode command (from capture)  
    buffer[2] = mode;  // Mode value (spectrum = 1, static = 0, etc.)
    
    SendCommand(buffer, 64);
}
```

### **Direct RGB Commands (New Implementation):**
```cpp
void HigroundController::SetAllColors(unsigned char* color_data, unsigned int num_leds)
{
    // This is what we need to discover/implement
    unsigned char buffer[64];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;  // Report ID
    buffer[1] = 0x03;  // Direct RGB command (to be discovered)
    
    // Send RGB data for each key
    // Pattern to be determined from protocol analysis
    
    SendCommand(buffer, 64);
}
```

## 🚀 **Practical Next Steps:**

### **1. Updated Capture Script:**
Focus on discovering direct RGB commands:

```powershell
# Test what Direct mode currently sends (even if it fails)
$device = "Keychron Gaming Keyboard"

Write-Host "Testing Direct mode attempts..."
.\openrgb.exe --device $device --mode "Direct" --color "FF0000"
Start-Sleep 2
.\openrgb.exe --device $device --mode "Direct" --color "00FF00" 
Start-Sleep 2
```

### **2. Build Template First:**
Get the basic structure working:
- Proper device detection ("Higround Keyboard")
- Copy working spectrum cycle command
- Add placeholder Direct mode

### **3. Iterate on Direct Mode:**
Once basic structure works:
- Test different command patterns for RGB
- Implement per-key control
- Test with OpenRGB effects

## 💡 **Key Insight:**
The fact that **effects don't work** confirms that the current controller only sends **mode switch commands**, not **per-key RGB data**. 

Your custom controller needs to implement the missing **Direct RGB protocol** that allows OpenRGB effects to control individual keys.

## 📋 **Success Criteria:**
✅ **Spectrum cycle still works** (copy existing mode commands)  
✅ **Direct mode works** (new per-key RGB implementation)  
✅ **Effects work** (OpenRGB can control individual keys)  
✅ **Device shows as "Higround Keyboard"**

**Want to start with the USB capture to see what the current Direct mode attempts are sending?** This will give us clues about the command structure even if it's not working properly.