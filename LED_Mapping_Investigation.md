# LED Mapping Investigation - Direct Mode IS Working!

## 🎉 **Great Discovery!**
Your device already has working Direct RGB control through the Keychron controller, but with incorrect LED mapping.

## 🔍 **Current Issues to Fix:**
1. **Incomplete LED count** - Not all LEDs are addressable
2. **Wrong LED positions** - LEDs light up in wrong spots  
3. **Poor zone setup** - Keyboard layout not properly defined
4. **Generic device name** - Shows as "Keychron" instead of "Higround"

## 📊 **Investigation Strategy:**

### **Step 1: Document Current LED Mapping**
In OpenRGB GUI, test each LED systematically:

```
Create a mapping document:
LED Index 0: Physical Position -> [Key Name] (e.g., "Esc", "Q", etc.)
LED Index 1: Physical Position -> [Key Name]  
LED Index 2: Physical Position -> [Key Name]
...continue for all working LEDs

Missing LEDs: [List keys that don't light up]
```

### **Step 2: Identify LED Count Issues**
```powershell
# Check current device info
.\openrgb.exe --device "Keychron Gaming Keyboard" --print-device

# Look for:
# - Total LED count
# - Zone information  
# - LED names (if any)
```

### **Step 3: Capture Working Direct Commands**
Since Direct mode IS working, capture successful LED commands:

```powershell
# Start USB capture, then test individual LEDs:
.\openrgb.exe --device "Keychron Gaming Keyboard" --mode "Direct"

# In OpenRGB GUI:
# - Set LED 0 to red
# - Set LED 1 to green  
# - Set LED 2 to blue
# - Continue testing each working LED
```

## 🔧 **What We Need to Fix:**

### **1. Correct LED Count**
Current Keychron controller probably has wrong LED count:
```cpp
// In RGBController_Higround.cpp SetupZones():
keyboard_zone.leds_count = 87;  // Adjust to your actual key count

// Common counts:
// 60% = ~61 keys
// TKL = ~87 keys  
// Full size = ~104 keys
// Your Higround = ??? keys
```

### **2. Fix LED Mapping**
Create proper key-to-LED mapping:
```cpp
// Define proper LED names based on your testing
leds[0].name = "Esc";      // If LED 0 lights up Esc key
leds[1].name = "F1";       // If LED 1 lights up F1 key
leds[2].name = "F2";       // etc.
```

### **3. Add Matrix Mapping** (Optional but recommended)
For proper 2D keyboard layout:
```cpp
// Create matrix map for keyboard layout
matrix_map_type* matrix = new matrix_map_type;
matrix->height = 6;        // Number of rows
matrix->width = 21;        // Number of columns
matrix->map = new unsigned int[matrix->height * matrix->width];

// Map physical positions to LED indices
// Row 0: [Esc=0] [F1=1] [F2=2] ...
// Row 1: [`=16] [1=17] [2=18] ...
```

## 🧪 **Testing Current Functionality:**

### **LED Mapping Test:**
```powershell
# Test each LED and document physical position
$device = "Keychron Gaming Keyboard"

# Test LEDs 0-20 systematically  
for ($i = 0; $i -lt 20; $i++) {
    Write-Host "Testing LED $i - which key lights up?"
    # Set LED $i to red in OpenRGB GUI
    Read-Host "Press Enter for next LED"
}
```

### **Find Missing LEDs:**
```powershell
# Try different LED indices to find the full range
# Current controller might be missing LEDs or have wrong indices
```

## 🎯 **Implementation Strategy:**

### **Phase 1: Copy Working Protocol** ⭐
The Direct RGB commands already work - we just need to copy them:

1. **Capture working LED commands** from Keychron controller
2. **Copy exact command structure** to Higround controller  
3. **Keep the working Direct mode implementation**

### **Phase 2: Fix LED Layout** 🔧  
Improve the keyboard mapping:

1. **Count total LEDs** on your keyboard
2. **Map each LED index** to correct key name
3. **Create proper zone setup** with correct LED count
4. **Add matrix mapping** for 2D layout

### **Phase 3: Enhance Features** ✨
Add better device identification:

1. **Change device name** to "Higround Keyboard"
2. **Add proper mode names** instead of "Mode Cycle X"  
3. **Optimize LED update performance**

## 📋 **Quick Investigation Commands:**

```powershell
# Get current device details
.\openrgb.exe --device "Keychron Gaming Keyboard" --print-device > current_device_info.txt

# List all modes  
.\openrgb.exe --device "Keychron Gaming Keyboard" --print-modes > current_modes.txt

# Test Direct mode
.\openrgb.exe --device "Keychron Gaming Keyboard" --mode "Direct" --color "FF0000"
```

## 🚀 **Much Easier Implementation:**

Since the protocol already works, your custom controller can:

```cpp
// Copy the working Direct RGB implementation from Keychron controller
void HigroundController::SetAllColors(unsigned char* color_data, unsigned int num_leds)
{
    // Use EXACTLY the same command structure as Keychron controller
    // Just fix the LED count and mapping
}

void RGBController_Higround::SetupZones()
{
    zone keyboard_zone;
    keyboard_zone.name = "Keyboard";
    keyboard_zone.type = ZONE_TYPE_MATRIX;
    
    // FIX: Use correct LED count for your keyboard
    keyboard_zone.leds_count = YOUR_ACTUAL_LED_COUNT;  // Not whatever Keychron uses
    
    // FIX: Add proper LED names
    for(unsigned int i = 0; i < led_count; i++)
    {
        led keyboard_led;
        keyboard_led.name = GetProperKeyName(i);  // Map to correct key names
        leds.push_back(keyboard_led);
    }
}
```

## 🔍 **Next Steps:**

### **1. Document Current LED Mapping** (30 min)
Test each LED in OpenRGB GUI and note which physical key lights up

### **2. Find Your Keyboard's Actual LED Count** (10 min)  
Count the RGB keys on your Higround keyboard

### **3. Copy Working Protocol** (30 min)
Capture USB traffic from working Direct mode LEDs

### **4. Build Improved Controller** (1 hour)
Use working protocol with correct LED mapping

**This is much better than starting from scratch!** The hard part (Direct RGB protocol) is already working - we just need to fix the mapping and device identification.

**Want to start by documenting the current LED mapping?** Test each LED index in OpenRGB and see which key lights up - this will tell us exactly what needs to be fixed!