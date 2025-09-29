#include <iostream>
#include <fstream>
#include <hidapi.h>

int main() {
    std::ofstream log("simple_test_log.txt");
    log << "Starting simple hidapi test..." << std::endl;
    
    // Initialize hidapi
    log << "Calling hid_init()..." << std::endl;
    int init_result = hid_init();
    log << "hid_init() returned: " << init_result << std::endl;
    
    if (init_result != 0) {
        log << "Failed to initialize hidapi" << std::endl;
        return -1;
    }
    
    log << "hidapi initialized successfully" << std::endl;
    log << "Enumerating HID devices..." << std::endl;
    
    // List all HID devices
    struct hid_device_info* devs = hid_enumerate(0x0, 0x0);
    struct hid_device_info* cur_dev = devs;
    int device_count = 0;
    
    while (cur_dev && device_count < 10) {
        log << "Device " << device_count << " - VID: 0x" << std::hex 
            << cur_dev->vendor_id << ", PID: 0x" << cur_dev->product_id << std::dec;
        if (cur_dev->product_string) {
            char product_name[256];
            wcstombs_s(nullptr, product_name, 256, cur_dev->product_string, _TRUNCATE);
            log << ", Product: " << product_name;
        }
        log << std::endl;
        cur_dev = cur_dev->next;
        device_count++;
    }
    
    log << "Total devices found: " << device_count << std::endl;
    hid_free_enumeration(devs);
    
    log << "Looking specifically for VID: 0x05AC, PID: 0x024F..." << std::endl;
    hid_device* dev = hid_open(0x05AC, 0x024F, nullptr);
    if (dev == nullptr) {
        log << "Device not found with those VID/PID" << std::endl;
    } else {
        log << "Found device with VID: 0x05AC, PID: 0x024F!" << std::endl;
        hid_close(dev);
    }
    
    hid_exit();
    log << "Test completed" << std::endl;
    return 0;
}