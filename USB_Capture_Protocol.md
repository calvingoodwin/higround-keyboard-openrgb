# USB Protocol Capture - Focus on Working Commands

## 🎯 **Goal**: Capture working commands from Keychron controller, then add Direct mode

## 📊 **Capture Plan:**

### **Step 1: Setup USB Capture**
1. **Download/Install Wireshark** with USBPcap component
2. **Start Wireshark** → Select USBPcap interface
3. **Filter for your device**: `usb.idVendor == 0x05ac && usb.idProduct == 0x024f`

### **Step 2: Capture Working Commands**
Test the functionality that DOES work:

```powershell
$device = "Keychron Gaming Keyboard"

# Start capture, then run these commands slowly (5 seconds between each):

Write-Host "Testing Spectrum Cycle (known working)..."
.\openrgb.exe --device "$device" --mode "Spectrum Cycle"
Start-Sleep 5

Write-Host "Testing Static color (if available)..."  
.\openrgb.exe --device "$device" --mode "Static" --color "FF0000"
Start-Sleep 5

Write-Host "Testing other modes..."
.\openrgb.exe --device "$device" --mode "Mode Cycle 0"
Start-Sleep 5
.\openrgb.exe --device "$device" --mode "Mode Cycle 1"  
Start-Sleep 5
```

### **Step 3: Capture Any Color Commands**
```powershell
# Test if basic color setting works (even if not called "Direct")
.\openrgb.exe --device "$device" --color "FF0000"  # Red
Start-Sleep 3
.\openrgb.exe --device "$device" --color "00FF00"  # Green  
Start-Sleep 3
.\openrgb.exe --device "$device" --color "0000FF"  # Blue
Start-Sleep 3
```

### **Step 4: Stop Capture & Analyze**
Save as `keychron_working_commands.pcap`

## 🔍 **Analysis Focus:**

Look for these patterns in the captured USB data:

### **Mode Switch Commands:**
```
Spectrum Cycle: [Report ID][Command][Mode Value][...]
Static Mode:    [Report ID][Command][Mode Value][Color Data][...]  
```

### **Color Commands (if any):**
```
Set Red:   [Report ID][Command][FF][00][00][...]
Set Green: [Report ID][Command][00][FF][00][...]
Set Blue:  [Report ID][Command][00][00][FF][...]
```

### **Report Structure:**
- **Size**: Usually 8, 32, or 64 bytes
- **Report ID**: First byte (often 0x00)
- **Command**: Second byte typically
- **Data**: Mode values, RGB values, etc.

## 🛠️ **Implementation Plan:**

### **Phase 1: Copy Working Commands**
Implement the commands that already work:
```cpp
void HigroundController::SetMode(unsigned char mode)
{
    // Based on captured spectrum cycle command
    unsigned char buffer[REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x??;  // Report ID from capture
    buffer[1] = 0x??;  // Mode command from capture
    buffer[2] = mode;  // Mode value
    
    SendCommand(buffer, REPORT_SIZE);
}
```

### **Phase 2: Add Direct Mode**
This is what we need to figure out/implement:
```cpp
void HigroundController::SetAllColors(unsigned char* color_data, unsigned int num_leds)
{
    // This is the NEW functionality we need to add
    // Send per-key RGB data for Direct mode
    
    // Pattern to be determined - might be:
    // [Report ID][Direct Command][LED data...]
    // or chunks of LED data if report size is limited
}
```

## 🧪 **Quick USB Capture Test Script:**

```powershell
# USB Capture Test Script
param([string]$DeviceName = "Keychron Gaming Keyboard")

Write-Host "=== USB Protocol Capture Test ===" -ForegroundColor Cyan
Write-Host "Make sure Wireshark is capturing USB traffic!" -ForegroundColor Yellow
Write-Host "Filter: usb.idVendor == 0x05ac && usb.idProduct == 0x024f" -ForegroundColor Gray
Read-Host "Press Enter when ready"

Write-Host "`n--- Testing Working Modes ---" -ForegroundColor Green

# Test spectrum cycle (known to work)
Write-Host "Spectrum Cycle..." -ForegroundColor White
& ".\openrgb.exe" --device $DeviceName --mode "Spectrum Cycle"
Start-Sleep 5

# Test static colors
Write-Host "Static Red..." -ForegroundColor White  
& ".\openrgb.exe" --device $DeviceName --mode "Static" --color "FF0000"
Start-Sleep 3

Write-Host "Static Green..." -ForegroundColor White
& ".\openrgb.exe" --device $DeviceName --mode "Static" --color "00FF00"  
Start-Sleep 3

Write-Host "Static Blue..." -ForegroundColor White
& ".\openrgb.exe" --device $DeviceName --mode "Static" --color "0000FF"
Start-Sleep 3

# Test other modes
Write-Host "Mode Cycle 0..." -ForegroundColor White
& ".\openrgb.exe" --device $DeviceName --mode "Mode Cycle 0"
Start-Sleep 4

Write-Host "Mode Cycle 1..." -ForegroundColor White  
& ".\openrgb.exe" --device $DeviceName --mode "Mode Cycle 1"
Start-Sleep 4

Write-Host "`n--- Test Complete ---" -ForegroundColor Cyan
Write-Host "Stop USB capture and analyze the data!" -ForegroundColor White
Write-Host "`nLook for:" -ForegroundColor Yellow
Write-Host "1. Report size (first few bytes show pattern length)" -ForegroundColor Gray
Write-Host "2. Mode command structure" -ForegroundColor Gray
Write-Host "3. Color data patterns" -ForegroundColor Gray
Write-Host "4. Any recurring command bytes" -ForegroundColor Gray
```

## 📋 **Expected Results:**

From the USB capture, we should see:
- **Mode switch commands** (spectrum cycle, static, etc.)
- **Color commands** (if static mode supports color setting)
- **Report structure** (size, format, command layout)

## 🎯 **Next Steps After Capture:**

1. **Document command structure** from working modes
2. **Implement working commands** in custom controller  
3. **Add Direct mode** using similar command structure
4. **Test effects work** with new Direct mode

## 💡 **Key Insight:**
We're not starting from scratch - we're **enhancing** an existing working controller by:
- ✅ **Copying** what works (spectrum cycle, static modes)
- ✅ **Adding** what's missing (Direct mode for per-key RGB)
- ✅ **Fixing** device identification ("Higround" instead of "Keychron")

**Ready to start the USB capture?** This will give us the foundation to build on!