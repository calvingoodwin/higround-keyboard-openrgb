/*---------------------------------------------------------*\
| HigroundController.cpp                                    |
|                                                           |
|   Driver for Higround RGB keyboards                       |
|                                                           |
|   Your Name                                    Date       |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "HigroundController.h"
#include <cstring>

/*---------------------------------------------------------*\
| Higround Protocol Constants                               |
| Based on USB capture analysis                             |
\*---------------------------------------------------------*/
#define HIGROUND_REPORT_SIZE            71
#define HIGROUND_REPORT_ID              0x00
#define HIGROUND_MODE_COMMAND           0x0402  // Mode switch: 04 02
#define HIGROUND_LED_PREFIX             0x8000  // LED control: 80 00

HigroundController::HigroundController(hid_device* dev_handle, const char* path, std::string dev_name)
{
    dev         = dev_handle;
    location    = path;
    name        = dev_name;
    
    // Initialize LED setup (required by Higround)
    InitializeLEDSetup();
}

HigroundController::~HigroundController()
{
    hid_close(dev);
}

void HigroundController::InitializeLEDSetup()
{
    // Send LED setup packets (from RGBKeyboardFixer analysis)
    // These appear to initialize LED indices/pages before RGB control
    
    unsigned char setup_packet[HIGROUND_REPORT_SIZE];
    memset(setup_packet, 0, sizeof(setup_packet));
    
    // Setup packet header
    setup_packet[0] = HIGROUND_REPORT_ID;  // Report ID (0x00)
    setup_packet[1] = 0x00;
    setup_packet[2] = 0x03;
    setup_packet[3] = 0x00;
    setup_packet[4] = 0x00;
    setup_packet[5] = 0x40;
    setup_packet[6] = 0x00;                  // LED setup command
    
    // Setup pattern from fixer: 00 0f 00 00 00 00 aa 55
    setup_packet[15] = 0x0f;                 // Pattern from capture
    setup_packet[21] = 0xaa;                 // Signature bytes
    setup_packet[22] = 0x55;
    
    // Send multiple setup packets for different LED ranges
    unsigned char led_base[] = {0x01, 0x05, 0x09, 0x0d, 0x11};
    
    for(int i = 0; i < 5; i++)
    {
        setup_packet[7] = led_base[i];
        SendCommand(setup_packet, sizeof(setup_packet));
    }
}

std::string HigroundController::GetDeviceLocation()
{
    return location;
}

std::string HigroundController::GetNameString()
{
    return name;
}

std::string HigroundController::GetSerialString()
{
    wchar_t serial[256];
    int ret = hid_get_serial_number_string(dev, serial, 256);
    
    if(ret != 0)
    {
        return "";
    }
    
    std::wstring wserial = serial;
    return std::string(wserial.begin(), wserial.end());
}

void HigroundController::SetColor(unsigned char red, unsigned char grn, unsigned char blu)
{
    // Set all LEDs to the same color
    unsigned char color_data[3] = {red, grn, blu};
    SetAllColors(color_data, 1);
}

void HigroundController::SetAllColors(unsigned char* color_data, unsigned int num_leds)
{
    /*---------------------------------------------------------*\
    | Set individual LED colors using 80 B G R pattern         |
    | Based on RGBKeyboardFixer protocol                       |
    \*---------------------------------------------------------*/
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    // Packet header from RGBKeyboardFixer
    buffer[0] = HIGROUND_REPORT_ID;    // Report ID (0x09)
    buffer[1] = 0x00;                  // bmRequestType related
    buffer[2] = 0x03;                  // Interface
    buffer[3] = 0x00;                  // wValue high
    buffer[4] = 0x00;                  // wIndex low  
    buffer[5] = 0x40;                  // Data length (64 bytes)
    buffer[6] = 0x00;                  // Padding
    
    // Pack colors starting at offset 7
    // Pattern: 80 [blue] [green] [red] per LED
    for(unsigned int i = 0; i < num_leds && i < 16; i++) // 16 LEDs max per packet
    {
        int offset = 7 + (i * 4);
        buffer[offset + 0] = 0x80;                          // Mode/brightness
        buffer[offset + 1] = color_data[i * 3 + 2];         // Blue
        buffer[offset + 2] = color_data[i * 3 + 1];         // Green
        buffer[offset + 3] = color_data[i * 3 + 0];         // Red
    }
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

void HigroundController::SetMode(unsigned char mode)
{
    /*---------------------------------------------------------*\
    | Set lighting mode using 04 02 command structure          |
    \*---------------------------------------------------------*/
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;  // Report ID
    buffer[1] = 0x00;
    buffer[2] = 0x40;  // Report size marker  
    buffer[3] = 0x00;
    buffer[4] = 0x04;  // Mode command byte 1
    buffer[5] = 0x02;  // Mode command byte 2
    buffer[6] = mode;  // Mode value
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

void HigroundController::SetBrightness(unsigned char brightness)
{
    /*---------------------------------------------------------*\
    | Set brightness level                                       |
    \*---------------------------------------------------------*/
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;                       // Report ID (if required)
    buffer[1] = HIGROUND_BRIGHTNESS_COMMAND; // Command byte
    buffer[2] = brightness;                 // Brightness value
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

void HigroundController::SetSpeed(unsigned char speed)
{
    /*---------------------------------------------------------*\
    | Set animation speed                                        |
    \*---------------------------------------------------------*/
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;                       // Report ID (if required)
    buffer[1] = HIGROUND_SPEED_COMMAND;     // Command byte
    buffer[2] = speed;                      // Speed value
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

void HigroundController::SaveSettings()
{
    /*---------------------------------------------------------*\
    | Save current settings to device memory                    |
    \*---------------------------------------------------------*/
    unsigned char buffer[HIGROUND_REPORT_SIZE];
    memset(buffer, 0x00, sizeof(buffer));
    
    buffer[0] = 0x00;                       // Report ID (if required)
    buffer[1] = HIGROUND_SAVE_COMMAND;      // Command byte
    
    SendCommand(buffer, HIGROUND_REPORT_SIZE);
}

void HigroundController::SendCommand(unsigned char* data, int length)
{
    /*---------------------------------------------------------*\
    | Send command to device using feature report              |
    \*---------------------------------------------------------*/
    hid_send_feature_report(dev, data, length);
}

bool HigroundController::ReceiveResponse(unsigned char* data, int length)
{
    /*---------------------------------------------------------*\
    | Receive response from device                               |
    | Returns true if successful, false otherwise               |
    \*---------------------------------------------------------*/
    int result = hid_read_timeout(dev, data, length, 1000); // 1 second timeout
    return (result > 0);
}