# Alternative Ways to Export Wireshark Data

## Option 1: Export Packet Dissections (Better)
1. File → Export Packet Dissections
2. Format: Plain text (.txt)
3. This gives human-readable packet details

## Option 2: Copy Individual Packets
1. Apply filter: `usb.idVendor == 0x05ac && usb.idProduct == 0x024f`
2. For each USB HID packet:
   - Right-click packet
   - Copy → All Visible Items
   - Paste into a text file

## Option 3: Save as JSON (if available)
1. Export Specified Packets
2. Choose JSON format if available
3. This preserves all packet data in structured format

## Option 4: Manual Copy Method
1. Select each important packet
2. In the packet details pane, expand "HID Report"
3. Right-click on the hex data
4. Copy → Bytes → Hex Stream
5. Paste each hex string with a label like:
   - Green: [hex data]
   - Red: [hex data] 
   - Blue: [hex data]

## What I need most:
Just the raw hex data from the HID reports for each color change.
Even a simple text file with the hex strings will work!