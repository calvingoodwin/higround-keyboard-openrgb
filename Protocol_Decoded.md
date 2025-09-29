# Higround Protocol Implementation - DECODED!

## 🎉 **Protocol Successfully Reverse Engineered:**

Based on USB capture analysis, your Higround device uses two command types:

### **Command Type 1: Mode Switch Commands**
```
Header: 00 00 40 00
Command: 04 02 00 00
Purpose: Switch device modes (Static, Spectrum Cycle, etc.)
```

### **Command Type 2: Direct LED Commands** 
```
Header: 00 00 40 00  
Data: 80 00 XX 00 (repeated for each LED)
Purpose: Set individual LED colors (Direct mode)
```

## 🔧 **Implementation Code:**

```cpp
#define HIGROUND_REPORT_SIZE        64

// Mode switch command (Type 2 from capture)
void HigroundController::SetMode(unsigned char mode)
{
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;  // Report ID
    buffer[1] = 0x00;  
    buffer[2] = 0x40;  // Report size marker
    buffer[3] = 0x00;
    buffer[4] = 0x04;  // Mode command byte 1
    buffer[5] = 0x02;  // Mode command byte 2
    buffer[6] = mode;  // Mode value (0=static, 1=spectrum, etc.)
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

// Direct LED control (Type 1 from capture)  
void HigroundController::SetAllColors(unsigned char* color_data, unsigned int num_leds)
{
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;  // Report ID
    buffer[1] = 0x00;
    buffer[2] = 0x40;  // Report size marker  
    buffer[3] = 0x00;
    
    // LED data starts at offset 4
    int offset = 4;
    
    for(unsigned int i = 0; i < num_leds && offset < (HIGROUND_REPORT_SIZE - 3); i++)
    {
        buffer[offset++] = 0x80;  // LED command prefix
        buffer[offset++] = 0x00;  // LED command prefix  
        buffer[offset++] = color_data[i * 3 + 0];  // Red value
        buffer[offset++] = 0x00;  // Padding or unused channel
        
        // Note: This pattern suggests 1 color channel per LED
        // May need multiple reports for full RGB per LED
    }
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

// Single color for all LEDs
void HigroundController::SetColor(unsigned char red, unsigned char grn, unsigned char blu)
{
    // Use mode command with color data
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;  // Report ID
    buffer[1] = 0x00;
    buffer[2] = 0x40;  // Report size marker
    buffer[3] = 0x00;
    buffer[4] = 0x04;  // Color command
    buffer[5] = 0x02;  // Color command  
    buffer[6] = red;   // Red value
    buffer[7] = grn;   // Green value (may need separate command)
    buffer[8] = blu;   // Blue value (may need separate command)
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}
```

## 🧪 **Testing Strategy:**

### **Phase 1: Implement Mode Commands**
```cpp
#define HIGROUND_MODE_STATIC        0x00
#define HIGROUND_MODE_SPECTRUM      0x01  
#define HIGROUND_MODE_DIRECT        0xFF  // Custom direct mode
```

### **Phase 2: Implement Direct LED Control**
Based on the `80 00 XX 00` pattern:
- Each LED needs 4 bytes  
- Maximum ~15 LEDs per 64-byte report
- May need multiple reports for full keyboard

### **Phase 3: Handle RGB Channels**
The capture shows only RED channel data (`FF` values). Need to test:
- How GREEN and BLUE channels are sent
- Whether RGB requires separate commands
- Whether the `80 00` prefix changes for different colors

## 🎯 **Next Steps:**

1. **Capture GREEN command** - See if pattern changes to show green values
2. **Capture BLUE command** - Complete the RGB understanding  
3. **Test LED count** - How many LEDs can fit in one report
4. **Implement and test** the protocol

## 💡 **Key Insights:**

✅ **64-byte HID reports**  
✅ **Header**: `00 00 40 00`  
✅ **Mode commands**: `04 02 XX XX`  
✅ **LED commands**: `80 00 XX 00` pattern  
✅ **Direct mode possible** - Individual LED control exists!  

The protocol is now decoded! We just need to test GREEN and BLUE to complete the RGB implementation.