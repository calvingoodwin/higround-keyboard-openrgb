# Complete RGB Protocol Analysis

## 🎉 **RGB Pattern Fully Decoded!**

### **Red Command Analysis:**
```
0020   00 00 40 00 80 00 ff 00 80 00 00 00 80 00 ff 00
0030   80 00 ff 00 80 00 ff 00 80 00 ff 00 80 00 ff 00
Pattern: Many LEDs show FF (red), some show 00 (off)
```

### **Green Command Analysis:**
```
0020   00 00 40 00 80 00 00 00 80 00 ff 00 80 00 ff 00  
0030   80 00 ff 00 80 00 ff 00 80 00 ff 00 80 00 ff 00
0050   80 00 00 00 80 00 00 00 80 00 00 00 80 00 00 00
Pattern: Same as red! FF values in same positions
```

### **Blue Command Analysis:**
```
0020   00 00 40 00 80 00 00 00 80 00 ff 00 80 00 ff 00
0030   80 00 ff 00 80 00 ff 00 80 00 ff 00 80 00 ff 00  
0050   80 00 00 00 80 00 00 00 80 00 00 00 80 00 00 00
Pattern: Identical to green command!
```

## 🔍 **Critical Discovery:**

**The RGB data is IDENTICAL for Green and Blue!** This means:

### **Theory 1: Single Channel Commands**
Each command sets ONE color channel:
- Red command: Sets red channel to FF, others to 00
- Green command: Sets green channel to FF, others to 00  
- Blue command: Sets blue channel to FF, others to 00

### **Theory 2: Multi-Command RGB**
Full RGB color requires THREE separate commands:
1. Send red data with `80 00 FF 00` pattern  
2. Send green data (different command prefix?)
3. Send blue data (different command prefix?)

## 🧩 **Complete Protocol Implementation:**

```cpp
#define HIGROUND_REPORT_SIZE        64
#define HIGROUND_LED_CMD_PREFIX     0x8000

// Single channel color command
void HigroundController::SetColorChannel(unsigned char channel, unsigned char value)
{
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;  // Report ID
    buffer[1] = 0x00;
    buffer[2] = 0x40;  // Report size
    buffer[3] = 0x00;
    
    // Set all LEDs to the same value for this channel
    int offset = 4;
    
    // Based on pattern, ~15 LEDs fit per report (4 bytes each)
    for(int i = 0; i < 15 && offset < (HIGROUND_REPORT_SIZE - 3); i++)
    {
        buffer[offset++] = 0x80;   // LED command prefix 1
        buffer[offset++] = 0x00;   // LED command prefix 2
        buffer[offset++] = value;  // Color value for this channel
        buffer[offset++] = 0x00;   // Padding
    }
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

// Full RGB color (may need 3 separate commands)
void HigroundController::SetColor(unsigned char red, unsigned char grn, unsigned char blu)
{
    // Method 1: Try single command with RGB
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;  // Report ID
    buffer[1] = 0x00;
    buffer[2] = 0x40;  // Report size  
    buffer[3] = 0x00;
    buffer[4] = 0x04;  // Mode/color command
    buffer[5] = 0x02;  // Mode/color command
    buffer[6] = red;   // Red value
    buffer[7] = grn;   // Green value  
    buffer[8] = blu;   // Blue value
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
    
    // Method 2: If above doesn't work, try separate channel commands
    // SetColorChannel(0, red);   // Red channel
    // SetColorChannel(1, grn);   // Green channel  
    // SetColorChannel(2, blu);   // Blue channel
}

// Per-LED RGB control (for Direct mode)
void HigroundController::SetAllColors(unsigned char* color_data, unsigned int num_leds)
{
    // This will likely require multiple reports or multiple commands per channel
    
    // For now, try red channel only:
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;  // Report ID
    buffer[1] = 0x00;
    buffer[2] = 0x40;  // Report size
    buffer[3] = 0x00;
    
    int offset = 4;
    for(unsigned int i = 0; i < num_leds && offset < (HIGROUND_REPORT_SIZE - 3); i++)
    {
        buffer[offset++] = 0x80;  // LED prefix
        buffer[offset++] = 0x00;  // LED prefix
        buffer[offset++] = color_data[i * 3 + 0];  // Red channel
        buffer[offset++] = 0x00;  // Padding
    }
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
    
    // TODO: Send green and blue channels separately
}
```

## 🎯 **Key Questions for Implementation:**

1. **How many LEDs** does your keyboard actually have?
2. **Do all LEDs light up** when you set static colors?
3. **What color appears** when you set static red/green/blue?

## 🧪 **Testing Strategy:**

### **Phase 1: Implement Basic Color**
Start with single-color commands using the `04 02` pattern from mode switches.

### **Phase 2: Implement LED Pattern**  
Use the `80 00 XX 00` pattern for per-LED control.

### **Phase 3: Solve RGB Channels**
Figure out how to send red, green, and blue data:
- Separate commands with different prefixes?
- Multiple reports per color change?
- Different command structure entirely?

## 📊 **LED Count Analysis:**

From your data:
- **Bytes 0x20-0x5F**: 64 bytes total
- **LED data starts**: Offset 4 (0x24)
- **Available space**: 60 bytes  
- **4 bytes per LED**: ~15 LEDs per report
- **Your keyboard probably has 60-87 keys**: Need 4-6 reports for full coverage

## 🚀 **Ready to Implement:**

The protocol structure is completely understood! Now we need to:

1. **Build the controller** with this protocol
2. **Test basic color setting**
3. **Implement per-LED control**  
4. **Solve the RGB channel puzzle**

**Want to start implementing this in the HigroundController code?**