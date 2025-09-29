#include <hidapi.h>
#include "HigroundController.h"

#define HIGROUND_VID 0x05AC
#define HIGROUND_KEYBOARD_1_PID 0x024F

// Minimal detection helper for standalone repo
hid_device* OpenHigroundDevice()
{
    struct hid_device_info* devs = hid_enumerate(HIGROUND_VID, HIGROUND_KEYBOARD_1_PID);
    struct hid_device_info* cur = devs;
    while(cur) {
        if(cur->interface_number == 0) {
            hid_device* d = hid_open_path(cur->path);
            hid_free_enumeration(devs);
            return d;
        }
        cur = cur->next;
    }
    hid_free_enumeration(devs);
    return nullptr;
}
