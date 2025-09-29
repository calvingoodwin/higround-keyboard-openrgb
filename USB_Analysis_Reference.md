# USB Protocol Analysis Quick Reference

## Tools for Protocol Analysis

### Windows Tools
- **USBlyzer** (Commercial): Complete USB protocol analyzer
- **Wireshark + USBPcap**: Free USB packet capture
- **HID Monitor**: Monitor HID device communication
- **Device Manager**: Find VID/PID and device details

### Linux Tools  
- **usbhid-dump**: Dump HID device reports
- **libusb**: Direct USB access for analysis
- **Wireshark**: USB packet capture
- **lsusb**: List USB devices

### Cross-Platform Tools
- **sigrok/PulseView**: Logic analyzer software
- **OpenVizsla**: Open source USB analyzer

## Common USB Analysis Workflow

### Step 1: Identify Device
```bash
# Linux
lsusb
lsusb -d 1234:5678 -v  # Detailed info for specific device

# Windows PowerShell  
Get-WmiObject Win32_PnPEntity | Where-Object {$_.Name -match "keyboard"}
```

### Step 2: Capture Traffic
```bash
# Linux - Monitor HID reports
sudo usbhid-dump -d 1234:5678

# Monitor specific interface
sudo usbhid-dump -d 1234:5678 -i 1
```

### Step 3: Analyze Patterns
Look for patterns when:
- Changing colors in official software
- Switching lighting modes
- Adjusting brightness/speed
- Saving settings

## USB HID Report Structure

### Typical HID Report Format
```
[Report ID] [Command/Data Bytes...] [Padding]
  1 byte      Variable length        To fixed size
```

### Common Report Sizes
- 8 bytes: Simple devices
- 32 bytes: Medium complexity
- 64 bytes: Complex devices
- 512+ bytes: Advanced devices

## Protocol Reverse Engineering

### Color Command Examples
```
Static Color:
00 01 FF 00 00 ...    // Red
00 01 00 FF 00 ...    // Green  
00 01 00 00 FF ...    // Blue

RGB Order Variations:
00 01 FF 00 00 ...    // RGB
00 01 00 00 FF ...    // BGR  
00 01 00 FF 00 ...    // GRB
```

### Mode Command Examples
```
Mode Change:
00 02 01 ...          // Mode 1 (Static)
00 02 02 ...          // Mode 2 (Rainbow)
00 02 03 ...          // Mode 3 (Wave)

With Parameters:
00 02 02 50 80 ...    // Rainbow, Speed=50, Brightness=80
```

### Per-Key RGB Examples
```
Chunk 1 (Keys 0-5):
00 03 00 FF0000 00FF00 0000FF FF00FF 00FFFF FFFF00 ...

Chunk 2 (Keys 6-11):  
00 03 06 880088 FF8800 8800FF ...
```

## Common HID Issues & Solutions

### Issue: Device Not Responding
```cpp
// Check report ID requirement
unsigned char buffer[64] = {0x00, ...};  // With report ID
// vs
unsigned char buffer[64] = {0x01, ...};   // Without report ID
```

### Issue: Wrong Data Format
```cpp  
// Some devices expect little-endian
uint16_t value = 0x1234;
buffer[0] = value & 0xFF;         // Low byte first
buffer[1] = (value >> 8) & 0xFF;  // High byte second
```

### Issue: Timing Requirements
```cpp
// Some devices need delays between commands
hid_write(dev, buffer1, size);
std::this_thread::sleep_for(std::chrono::milliseconds(10));
hid_write(dev, buffer2, size);
```

## HID Device Investigation

### Get Device Capabilities
```cpp
// Check report descriptor
hid_device* dev = hid_open(vid, pid, nullptr);
unsigned char desc[4096];
int res = hid_get_report_descriptor(dev, desc, sizeof(desc));
```

### Test Basic Communication
```cpp
// Try simple ping/info command
unsigned char buffer[64] = {0x00, 0xFF, 0x00, ...};
int res = hid_write(dev, buffer, 64);
if(res < 0) {
    // Check error
    const wchar_t* err = hid_error(dev);
}
```

## Keyboard Layout Mapping

### Standard Key Positions
```
Row 0: Esc, F1-F12, Print, Scroll, Pause
Row 1: ~, 1-9, 0, -, =, Backspace  
Row 2: Tab, Q-P, [, ], \
Row 3: Caps, A-L, ;, ', Enter
Row 4: Shift, Z-M, ,, ., /, Shift  
Row 5: Ctrl, Win, Alt, Space, Alt, Win, Menu, Ctrl
```

### Matrix Mapping Example
```cpp
// 6 rows x 21 columns for full keyboard
unsigned int matrix[6][21] = {
    {0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, ...},  // Row 0
    {16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, -1, -1, ...}, // Row 1
    // ... continue for all rows
    // Use -1 (0xFFFFFFFF) for empty positions
};
```

## Debugging Commands

### Linux Debug Commands
```bash  
# Monitor all HID events
sudo usbhid-dump

# Monitor specific device with timestamps
sudo usbhid-dump -d 1234:5678 -t

# Continuous monitoring  
sudo usbhid-dump -d 1234:5678 -f

# Save to file for analysis
sudo usbhid-dump -d 1234:5678 > capture.txt
```

### Windows Debug (PowerShell)
```powershell
# List HID devices
Get-WmiObject Win32_PnPEntity | Where-Object {$_.PNPClass -eq "HIDClass"}

# Get device details
Get-WmiObject Win32_USBHub | Format-List *
```

## Common Protocol Patterns

### Razer-Style Protocol
```
Report Structure: [Status][Transaction][Remaining][Protocol][Command][Arguments][CRC]
Example: 00 1F 00 00 02 07 0F 03 00 FF 00 00 ... CRC CRC
```

### Corsair-Style Protocol  
```
Packet Header: [0x08][Length][Command][...]
Color Data: 08 04 01 RGB RGB RGB ...
```

### Logitech-Style Protocol
```
Feature Report: [0x10][Command][Sub-command][Data...]
Color: 10 0C 3C 01 FF 00 00 ...
```

This reference should help you quickly analyze and understand your Higround device's communication protocol!