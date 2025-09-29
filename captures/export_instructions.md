# Exporting Wireshark Data for Analysis

## Option 1: Export as Text (Recommended)
1. Apply filter: `usb.idVendor == 0x05ac && usb.idProduct == 0x024f`
2. File → Export Specified Packets...
3. Choose "Displayed" packets only
4. Format: Plain text (.txt)
5. Save as: `higround_usb_data.txt`

## Option 2: Export as CSV  
1. Same filter as above
2. File → Export Specified Packets...
3. Format: CSV (.csv)
4. Save as: `higround_usb_data.csv`

## Option 3: Export Packet Dissections
1. File → Export Packet Dissections
2. Format: Plain text
3. This gives detailed breakdown of each packet

## What I need to see:
- The raw hex data from each USB HID report
- Timestamps to identify green → red → blue sequence
- USB transfer details (direction, data length)

The plain text export will show me:
- Packet details
- Hex dumps of the actual USB data
- Which packets correspond to each color change

Save the exported file to the captures folder and I can analyze the exact protocol patterns!