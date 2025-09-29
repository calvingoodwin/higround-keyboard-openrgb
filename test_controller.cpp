#include <iostream>
#include <windows.h>
#include "Controllers/HigroundController/HigroundController.h"
#include <hidapi.h>

int main() {
    std::cout << "Testing Higround Controller..." << std::endl;
    
    // Initialize hidapi
    std::cout << "Initializing hidapi..." << std::endl;
    if (hid_init() != 0) {
        std::cerr << "Failed to initialize hidapi" << std::endl;
        std::cout << "Press any key to exit...";
        std::cin.get();
        return -1;
    }
    
    std::cout << "Looking for Higround device (VID: 0x05AC, PID: 0x024F)..." << std::endl;
    
    // Look for Higround device (VID: 0x05AC, PID: 0x024F) - find keyboard interface (interface 0)
    hid_device* dev = nullptr;
    struct hid_device_info* devs = hid_enumerate(0x05AC, 0x024F);
    struct hid_device_info* cur_dev = devs;
    
    while (cur_dev) {
        if (cur_dev->interface_number == 1) { // HID interface
            dev = hid_open_path(cur_dev->path);
            break;
        }
        cur_dev = cur_dev->next;
    }
    hid_free_enumeration(devs);
    
    if (dev == nullptr) {
        std::cout << "Higround keyboard not found. Make sure it's connected and try again." << std::endl;
        std::cout << "Checking for any HID devices..." << std::endl;
        
        // List all HID devices to help debug
        struct hid_device_info* devs = hid_enumerate(0x0, 0x0);
        struct hid_device_info* cur_dev = devs;
        int device_count = 0;
        
        while (cur_dev) {
            if (device_count < 10) { // Show first 10 devices
                std::cout << "Found device - VID: 0x" << std::hex << cur_dev->vendor_id 
                         << ", PID: 0x" << cur_dev->product_id << std::dec;
                if (cur_dev->product_string) {
                    std::wcout << L", Product: " << cur_dev->product_string;
                }
                std::cout << std::endl;
            }
            cur_dev = cur_dev->next;
            device_count++;
        }
        std::cout << "Total HID devices found: " << device_count << std::endl;
        hid_free_enumeration(devs);
        
        hid_exit();
        std::cout << "Press any key to exit...";
        std::cin.get();
        return -1;
    }
    
    std::cout << "Found Higround keyboard!" << std::endl;
    
    // Create controller instance
    try {
        HigroundController controller(dev, "test", "Higround Test");
        
        std::cout << "Controller created successfully!" << std::endl;
        std::cout << "Device name: " << controller.GetNameString() << std::endl;
        
        std::cout << "Testing color changes - watch your keyboard!" << std::endl;
        
        // Test basic color setting
        std::cout << "Testing red color..." << std::endl;
        controller.SetColor(255, 0, 0);
        Sleep(2000);
        
        std::cout << "Testing green color..." << std::endl;
        controller.SetColor(0, 255, 0);
        Sleep(2000);
        
        std::cout << "Testing blue color..." << std::endl;
        controller.SetColor(0, 0, 255);
        Sleep(2000);
        
        std::cout << "Testing white color..." << std::endl;
        controller.SetColor(255, 255, 255);
        Sleep(2000);
        
        std::cout << "Test completed successfully!" << std::endl;
        std::cout << "Press Enter to exit..." << std::endl;
        std::cin.get();
        
    } catch (const std::exception& e) {
        std::cerr << "Error testing controller: " << e.what() << std::endl;
    }
    
    hid_close(dev);
    hid_exit();
    
    std::cout << "Press any key to exit...";
    std::cin.get();
    return 0;
}