#include <iostream>
#include <fstream>
#include <windows.h>
#include <hidapi.h>

int main() {
    std::ofstream log("device_info_log.txt");
    log << "Analyzing Higround device interfaces..." << std::endl;
    
    if (hid_init() != 0) {
        log << "Failed to initialize hidapi" << std::endl;
        return -1;
    }
    
    log << "Enumerating all interfaces for VID 0x05AC, PID 0x024F..." << std::endl;
    
    // Enumerate all devices with this VID/PID
    struct hid_device_info* devs = hid_enumerate(0x05AC, 0x024F);
    struct hid_device_info* cur_dev = devs;
    int interface_count = 0;
    
    while (cur_dev) {
        log << "Interface " << interface_count << ":" << std::endl;
        log << "  Path: " << (cur_dev->path ? cur_dev->path : "NULL") << std::endl;
        log << "  Interface: " << cur_dev->interface_number << std::endl;
        log << "  Usage Page: 0x" << std::hex << cur_dev->usage_page << std::dec << std::endl;
        log << "  Usage: 0x" << std::hex << cur_dev->usage << std::dec << std::endl;
        
        // Try to open each interface
        hid_device* dev = hid_open_path(cur_dev->path);
        if (dev) {
            log << "  Successfully opened interface " << interface_count << std::endl;
            
            // Get device info
            wchar_t wstr[256];
            if (hid_get_manufacturer_string(dev, wstr, 256) == 0) {
                char mfg[256];
                wcstombs_s(nullptr, mfg, 256, wstr, _TRUNCATE);
                log << "  Manufacturer: " << mfg << std::endl;
            }
            
            if (hid_get_product_string(dev, wstr, 256) == 0) {
                char prod[256];
                wcstombs_s(nullptr, prod, 256, wstr, _TRUNCATE);
                log << "  Product: " << prod << std::endl;
            }
            
            // Try a simple test write on this interface
            unsigned char test_data[64] = {0};
            test_data[0] = 0x00;
            test_data[1] = 0x00;
            test_data[2] = 0x40;
            test_data[3] = 0x00;
            test_data[4] = 0x80;
            test_data[5] = 0x00;
            
            int result = hid_write(dev, test_data, 64);
            log << "  Test write result: " << result << std::endl;
            
            if (result < 0) {
                log << "  Error: " << hid_error(dev) << std::endl;
            }
            
            hid_close(dev);
        } else {
            log << "  Failed to open interface " << interface_count << std::endl;
        }
        
        log << std::endl;
        cur_dev = cur_dev->next;
        interface_count++;
    }
    
    log << "Total interfaces found: " << interface_count << std::endl;
    hid_free_enumeration(devs);
    hid_exit();
    
    log << "Device analysis completed" << std::endl;
    return 0;
}