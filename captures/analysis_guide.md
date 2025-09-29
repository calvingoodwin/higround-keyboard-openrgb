# USB Capture Analysis for Higround Keyboard
# This will help us extract HID data from the Wireshark capture

# Since we can't directly parse .pcapng files in this environment,
# let's create a guide for manual analysis

## Analysis Steps:

1. **Open the capture in Wireshark**
   - Filter: `usb.idVendor == 0x05ac && usb.idProduct == 0x024f`
   - Look for USB HID reports (URB_INTERRUPT out)

2. **Find the color change sequences**
   - Green color change packets
   - Red color change packets  
   - Blue color change packets

3. **Extract the hex data**
   - Right-click on each HID report
   - Copy → Bytes → Hex Stream
   - Save each hex pattern

4. **Compare patterns**
   - Look for differences between green/red/blue
   - Identify where RGB values appear
   - Find consistent header/command structure

## Expected patterns to look for:
- Report ID (usually first byte)
- Command bytes 
- RGB color data
- Any checksums or padding

## Save the hex data here for analysis:
# Green: [paste hex data here]
# Red:   [paste hex data here]  
# Blue:  [paste hex data here]