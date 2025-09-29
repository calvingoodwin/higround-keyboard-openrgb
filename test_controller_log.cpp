#include <iostream>
#include <fstream>
#include <windows.h>
#include "Controllers/HigroundController/HigroundController.h"
#include <hidapi.h>

int main() {
    std::ofstream log("test_log.txt");
    log << "Testing Higround Controller..." << std::endl;
    
    // Initialize hidapi
    log << "Initializing hidapi..." << std::endl;
    if (hid_init() != 0) {
        log << "Failed to initialize hidapi" << std::endl;
        return -1;
    }
    
    log << "Looking for Higround device (VID: 0x05AC, PID: 0x024F)..." << std::endl;
    
    // Look for Higround device (VID: 0x05AC, PID: 0x024F)
    hid_device* dev = hid_open(0x05AC, 0x024F, nullptr);
    if (dev == nullptr) {
        log << "Higround keyboard not found. Listing available devices:" << std::endl;
        
        // List all HID devices to help debug
        struct hid_device_info* devs = hid_enumerate(0x0, 0x0);
        struct hid_device_info* cur_dev = devs;
        int device_count = 0;
        
        while (cur_dev && device_count < 20) {
            log << "Device " << device_count << " - VID: 0x" << std::hex 
                << cur_dev->vendor_id << ", PID: 0x" << cur_dev->product_id << std::dec;
            if (cur_dev->product_string) {
                // Convert wide string to regular string for logging
                char product_name[256];
                wcstombs_s(nullptr, product_name, 256, cur_dev->product_string, _TRUNCATE);
                log << ", Product: " << product_name;
            }
            log << std::endl;
            cur_dev = cur_dev->next;
            device_count++;
        }
        log << "Total devices checked: " << device_count << std::endl;
        hid_free_enumeration(devs);
        
        hid_exit();
        log << "Exiting - device not found" << std::endl;
        return -1;
    }
    
    log << "Found Higround keyboard!" << std::endl;
    
    // Create controller instance
    try {
        HigroundController controller(dev, "test", "Higround Test");
        
        log << "Controller created successfully!" << std::endl;
        log << "Device name: " << controller.GetNameString() << std::endl;
        
        log << "Testing color commands..." << std::endl;
        
        // Test basic color setting
        log << "Setting red color..." << std::endl;
        controller.SetColor(255, 0, 0);
        Sleep(1000);
        
        log << "Setting green color..." << std::endl;
        controller.SetColor(0, 255, 0);
        Sleep(1000);
        
        log << "Setting blue color..." << std::endl;
        controller.SetColor(0, 0, 255);
        Sleep(1000);
        
        log << "Test completed successfully!" << std::endl;
        
    } catch (const std::exception& e) {
        log << "Error testing controller: " << e.what() << std::endl;
    }
    
    hid_close(dev);
    hid_exit();
    
    log << "Program finished successfully" << std::endl;
    return 0;
}