# USB Protocol Capture Plan for Higround Keyboard

## Setup
1. Start Wireshark with USB capture
2. Filter for your Higround keyboard (VID: 0x05AC, PID: 0x024F)
3. Capture each color change individually

## Capture Sequence
Please capture these in order and save each as a separate file:

1. **red_capture.pcap** - Set keyboard to pure red (255, 0, 0)
2. **green_capture.pcap** - Set keyboard to pure green (0, 255, 0) 
3. **blue_capture.pcap** - Set keyboard to pure blue (0, 0, 255)
4. **white_capture.pcap** - Set keyboard to white (255, 255, 255)
5. **off_capture.pcap** - Turn off LEDs (0, 0, 0)

## Analysis Focus
We need to look for:
- Command patterns that differ between colors
- Where RGB values appear in the data
- Any header/prefix patterns
- Report IDs and data structure

## File Organization
Save all capture files to: `C:\Users\Calvin\Desktop\Higround OpenRGB\captures\`

This will help us identify:
1. The correct command structure
2. Where color data goes in the packets
3. Any additional parameters needed