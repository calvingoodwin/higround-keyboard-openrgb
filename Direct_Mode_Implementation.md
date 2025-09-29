# Direct Mode Implementation Guide

## 🎯 **Your Priority: Enable Direct Mode for Effects**

The main issue is that your device lacks proper **Direct mode** support, which is essential for:
- OpenRGB effects plugins
- Per-key RGB control  
- Third-party integrations
- Individual LED addressing

## 🔍 **Current vs Needed Functionality:**

### **What You Currently Have:** ❌
- Generic device name  
- "Mode Cycle 0", "Mode Cycle 1" etc.
- Limited or no Direct mode
- Basic spectrum cycle works

### **What You Need:** ✅  
- "Higround Keyboard" device name
- "Direct", "Static", "Rainbow", etc. mode names
- **Full Direct mode** - per-key RGB control
- All modes working with proper names

## 🛠️ **Implementation Focus Areas:**

### **1. Direct Mode Implementation (CRITICAL)**

This is the most important function for effects support:

```cpp
void RGBController_Higround::DeviceUpdateLEDs()
{
    if(active_mode == 0) // Direct mode
    {
        // CRITICAL: This enables effects to work
        // Must send individual LED colors to device
        
        // Method A: Send all LEDs at once (preferred)
        unsigned char* color_data = new unsigned char[leds.size() * 3];
        for(size_t i = 0; i < leds.size(); i++)
        {
            color_data[i * 3 + 0] = RGBGetRValue(colors[i]);
            color_data[i * 3 + 1] = RGBGetGValue(colors[i]);
            color_data[i * 3 + 2] = RGBGetBValue(colors[i]);
        }
        controller->SetAllColors(color_data, leds.size());
        delete[] color_data;
        
        // Method B: Send LEDs individually (if bulk not supported)
        // for(size_t i = 0; i < leds.size(); i++)
        // {
        //     controller->SetSingleLED(i, colors[i]);
        // }
    }
    else
    {
        // Other modes use device's built-in effects
        DeviceUpdateMode();
    }
}
```

### **2. Per-LED Control Functions**

You need to implement these in `HigroundController.cpp`:

```cpp
void HigroundController::SetSingleLED(unsigned int led_index, unsigned char red, unsigned char grn, unsigned char blu)
{
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    // Based on your protocol analysis:
    buffer[0] = 0x00;           // Report ID
    buffer[1] = 0x02;           // Single LED command  
    buffer[2] = led_index;      // LED index
    buffer[3] = red;            // Red value
    buffer[4] = grn;            // Green value
    buffer[5] = blu;            // Blue value
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

void HigroundController::SetAllColors(unsigned char* color_data, unsigned int num_leds)
{
    // Send color data in chunks (USB reports are size-limited)
    const unsigned int colors_per_packet = (HIGROUND_REPORT_SIZE - 3) / 3;
    
    for(unsigned int led = 0; led < num_leds; led += colors_per_packet)
    {
        unsigned char buffer[HIGROUND_REPORT_SIZE];
        memset(buffer, 0x00, sizeof(buffer));
        
        buffer[0] = 0x00;       // Report ID
        buffer[1] = 0x03;       // Bulk LED command
        buffer[2] = led;        // Starting LED index
        
        unsigned int leds_in_packet = std::min(colors_per_packet, num_leds - led);
        memcpy(buffer + 3, color_data + (led * 3), leds_in_packet * 3);
        
        SendCommand(buffer, HIGROUND_REPORT_SIZE);
    }
}
```

## 🧪 **Testing Direct Mode:**

### **Test Script for Direct Mode:**
```powershell
# Test individual LED control (key to effects working)
$device = "Higround Keyboard"  # After your controller is implemented

# Test individual key colors  
.\openrgb.exe --device $device --mode "Direct" --led 0 --color "FF0000"   # First key red
.\openrgb.exe --device $device --mode "Direct" --led 1 --color "00FF00"   # Second key green  
.\openrgb.exe --device $device --mode "Direct" --led 2 --color "0000FF"   # Third key blue

# Test effects compatibility
# This should work once Direct mode is properly implemented
.\openrgb.exe --plugin "Effect Engine" --effect "Rainbow"
```

## 🎯 **Protocol Capture for Direct Mode:**

Since your device already works with OpenRGB somewhat, capture what the current controller sends:

### **Capture Commands:**
```powershell
# Start USB capture, then run these OpenRGB commands:

# Whatever Direct mode functionality currently exists:
.\openrgb.exe --device "CurrentDeviceName" --mode "Direct" --color "FF0000"

# Try setting colors via CLI (may fail, but capture what it attempts):
.\openrgb.exe --device "CurrentDeviceName" --color "00FF00"  
.\openrgb.exe --device "CurrentDeviceName" --color "0000FF"

# Capture working spectrum cycle for comparison:
.\openrgb.exe --device "CurrentDeviceName" --mode "Spectrum Cycle"
```

### **Look for These Patterns:**
1. **Single Color Commands** - When setting uniform color
2. **Mode Change Commands** - When switching to spectrum cycle  
3. **Any Per-LED Attempts** - Even if they don't work currently

## 🚀 **Quick Implementation Test:**

### **Step 1: Build Template with Correct Detection**
```powershell
# Your template already has correct VID/PID (0x05AC/0x024F)
# Build and test detection first

cd "C:\path\to\OpenRGB"
qmake OpenRGB.pro
nmake

# Test - should show "Higround Keyboard" instead of generic name
.\openrgb.exe --list-devices
```

### **Step 2: Implement Basic Direct Mode**
Start with simple single-color Direct mode:

```cpp
void HigroundController::SetColor(unsigned char red, unsigned char grn, unsigned char blu)
{
    // Start with whatever command currently works for spectrum cycle
    // Modify it to set a static color instead
    
    unsigned char buffer[64];  // Adjust based on current working device
    memset(buffer, 0x00, sizeof(buffer));
    
    // Copy pattern from working spectrum cycle command
    // But modify to set static RGB values
    buffer[0] = 0x00;  // Report ID (from analysis)
    buffer[1] = 0x01;  // Static color command (guess - adjust based on capture)
    buffer[2] = red;   // Red
    buffer[3] = grn;   // Green  
    buffer[4] = blu;   // Blue
    
    SendCommand(buffer, 64);
}
```

### **Step 3: Test Basic Functionality**
```powershell
# After implementing basic SetColor:
.\openrgb.exe --device "Higround Keyboard" --mode "Direct" --color "FF0000"
.\openrgb.exe --device "Higround Keyboard" --mode "Direct" --color "00FF00"
.\openrgb.exe --device "Higround Keyboard" --mode "Direct" --color "0000FF"
```

## 📋 **Implementation Checklist:**

### **Phase 1: Basic Direct Mode** ⭐ **START HERE**
- [ ] Build template with correct VID/PID
- [ ] Test device detection ("Higround Keyboard" appears)
- [ ] Capture current controller's USB commands  
- [ ] Implement basic `SetColor()` function
- [ ] Test single-color Direct mode

### **Phase 2: Per-Key Direct Mode** 🎯 **CRITICAL FOR EFFECTS**
- [ ] Implement `SetAllColors()` for bulk LED update
- [ ] Implement `SetSingleLED()` for individual control
- [ ] Test per-key RGB control
- [ ] Verify effects compatibility

### **Phase 3: Proper Mode Names**
- [ ] Replace "Mode Cycle X" with descriptive names
- [ ] Add mode parameters (speed, brightness)  
- [ ] Test all modes work with new names

## 🎯 **Success Test:**

Once Direct mode is working, this should succeed:
```powershell
# Rainbow pattern on individual keys
.\openrgb.exe --device "Higround Keyboard" --mode "Direct"
# Then use OpenRGB effects or manually set different colors per key
```

**The key is getting that Direct mode working properly - that's what unlocks effects support!**

Would you like to start with the USB capture to understand the current protocol, or build the template first to test detection?