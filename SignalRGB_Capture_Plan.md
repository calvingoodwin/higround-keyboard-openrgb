# SignalRGB Protocol Capture Plan for Your Higround Device

## 🎯 Your Device Info:
- **VID**: 0x05AC (Apple Inc.)
- **PID**: 0x024F  
- **Interface**: 1 (MI_01)
- **HID Collection**: 3 (Col03)

## 📊 Capture Strategy:

Since SignalRGB can control your device with spectrum cycle, we'll capture that communication to understand the protocol.

### Step 1: Setup USB Capture

#### Install Wireshark + USBPcap:
```powershell
# Download Wireshark from: https://www.wireshark.org/
# Make sure to install USBPcap component during installation
```

#### Alternative - Use built-in Windows USB logging:
```powershell
# Enable USB logging (requires admin PowerShell)
logman create trace usbtrace -p Microsoft-Windows-USB-USBPORT -o usbtrace.etl
logman start usbtrace
```

### Step 2: Prepare Capture Environment

```powershell
# Close any other RGB software
Get-Process "*rgb*" | Stop-Process -Force

# Make sure SignalRGB is closed initially
Get-Process "SignalRgb*" | Stop-Process -Force
```

### Step 3: Capture SignalRGB Communication

#### Phase A: Basic Color Commands
1. **Start USB capture** (Wireshark or logging)
2. **Launch SignalRGB**
3. **Find your keyboard** in SignalRGB
4. **Perform these actions slowly** (5 seconds between each):
   - Set solid **RED** color
   - Set solid **GREEN** color  
   - Set solid **BLUE** color
   - Set solid **WHITE** color
   - Set solid **BLACK** (off)
5. **Stop capture**
6. **Save as** `higround_colors.pcap`

#### Phase B: Animation/Effects
1. **Start new capture**
2. **In SignalRGB**, apply these effects:
   - **Spectrum cycle** (the one you mentioned works)
   - Any **static** effect
   - Any **breathing** effect (if available)
   - Change **brightness** (if available)
3. **Stop capture** 
4. **Save as** `higround_effects.pcap`

### Step 4: Analyze Captured Data

#### In Wireshark:
```
# Filter for your device (replace with actual values if different)
usb.idVendor == 0x05ac && usb.idProduct == 0x024f

# Look for HID reports
usb.transfer_type == 0x01

# Focus on outgoing data (host to device)
usb.endpoint_address.direction == 0
```

#### What to Look For:

**Red Color Command Pattern:**
```
Timestamp: ...
Data: [00 ?? FF 00 00 ...] or similar pattern
```

**Green Color Command Pattern:**  
```
Timestamp: ...
Data: [00 ?? 00 FF 00 ...] or similar pattern
```

**Spectrum Cycle Start:**
```
Timestamp: ...
Data: [00 ?? ?? ?? ...] (mode command)
```

### Step 5: Document Patterns

Create a file `protocol_analysis.txt`:
```
=== HIGROUND PROTOCOL ANALYSIS ===
Device: VID_05AC&PID_024F

OBSERVATIONS:
- Report Size: __ bytes
- Report ID: 0x__ (first byte, if used)

COLOR COMMANDS:
Red:   [__ __ FF 00 00 ...]  
Green: [__ __ 00 FF 00 ...]
Blue:  [__ __ 00 00 FF ...]
Off:   [__ __ 00 00 00 ...]

MODE COMMANDS:
Spectrum: [__ __ __ __ ...]
Static:   [__ __ __ __ ...]

BRIGHTNESS:
Low:  [__ __ __ ...]
High: [__ __ __ ...]
```

## 🔍 Quick Analysis Tips:

### Common Apple HID Patterns:
Apple devices often use:
- **64-byte reports** 
- **Report ID in first byte**
- **Command structure**: `[Report ID][Command][Parameters][Padding]`

### Expected Patterns:
```
Basic Color: [00][01][R][G][B][00][00][00]...
Mode Change: [00][02][Mode][Speed][Bright][00]...
```

### RGB vs BGR:
Some devices use BGR order:
```
Red displayed:   [00][01][00][00][FF]  // BGR format
Green displayed: [00][01][00][FF][00]  // BGR format  
Blue displayed:  [00][01][FF][00][00]  // BGR format
```

## 🧪 Testing Your Analysis:

Once you identify the pattern, test it by updating `HigroundController.cpp`:

```cpp
void HigroundController::SetColor(unsigned char red, unsigned char grn, unsigned char blu)
{
    unsigned char buffer[64];  // Adjust size based on your analysis
    memset(buffer, 0x00, sizeof(buffer));
    
    // Update based on your captured pattern:
    buffer[0] = 0x00;  // Report ID (if used)
    buffer[1] = 0x01;  // Command byte (from analysis)
    buffer[2] = red;   // Red (or Blue if BGR)
    buffer[3] = grn;   // Green
    buffer[4] = blu;   // Blue (or Red if BGR)
    
    SendCommand(buffer, sizeof(buffer));
}
```

## 🚀 Quick Test After Analysis:

```powershell
# Build with updated values
cd "C:\path\to\OpenRGB"
qmake OpenRGB.pro
nmake

# Test detection
.\openrgb.exe --list-devices | findstr "Higround"

# Test basic colors
.\openrgb.exe --device "Higround" --mode "Direct" --color "FF0000"  # Red
.\openrgb.exe --device "Higround" --mode "Direct" --color "00FF00"  # Green  
.\openrgb.exe --device "Higround" --mode "Direct" --color "0000FF"  # Blue
```

## 🎯 Success Indicators:

✅ **Wireshark shows USB traffic** when SignalRGB changes colors  
✅ **Clear pattern emerges** for color commands  
✅ **Spectrum cycle command identified**  
✅ **Report size determined** (likely 8, 32, or 64 bytes)  
✅ **RGB or BGR order confirmed**

## ⚠️ Important Notes:

1. **Apple VID means** your device might follow Apple HID conventions
2. **Interface 1, Collection 3** suggests this is a specific HID interface
3. **SignalRGB compatibility** means the protocol is likely straightforward
4. **Multiple interfaces** - your keyboard might have separate interfaces for keys and RGB

The fact that SignalRGB already works with it is great news - it means the protocol is documented somewhere in SignalRGB's code or follows standard patterns!

Would you like me to help you set up the USB capture, or do you want to proceed with the analysis once you have the capture data?