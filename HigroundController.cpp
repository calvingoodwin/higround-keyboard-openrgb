#include "HigroundController.h"
#include <cstring>

#define HIGROUND_REPORT_SIZE            71
#define HIGROUND_REPORT_ID              0x00

HigroundController::HigroundController(hid_device* dev_handle, const char* path, std::string dev_name)
{
    dev         = dev_handle;
    location    = path;
    name        = dev_name;
    InitializeLEDSetup();
}

HigroundController::~HigroundController()
{
    hid_close(dev);
}

... // existing code preserved in source repository
