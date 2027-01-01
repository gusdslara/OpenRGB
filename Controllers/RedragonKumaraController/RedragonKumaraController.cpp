/*---------------------------------------------------------*\
| RedragonKumaraController.cpp                              |
|                                                           |
|   Driver for Redragon Kumara Elite Pro (K552-KRS)         |
|                                                           |
|   Gustavo Lara (gusdslara)                    27 Nov 2026 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <chrono>
#include <thread>
#include "LogManager.h"
#include "RedragonKumaraController.h"
#include "StringUtils.h"

using namespace std::chrono_literals;

#define REDRAGON_KUMARA_REPORT_ID               0x07
#define REDRAGON_KUMARA_REPORT_SIZE             8

RedragonKumaraController::RedragonKumaraController(hid_device* dev_handle, const hid_device_info& info, std::string dev_name)
{
    dev         = dev_handle;
    location    = info.path;
    name        = dev_name;
}

RedragonKumaraController::~RedragonKumaraController()
{
    hid_close(dev);
}

std::string RedragonKumaraController::GetDeviceLocation()
{
    return("HID: " + location);
}

std::string RedragonKumaraController::GetNameString()
{
    return(name);
}

std::string RedragonKumaraController::GetSerialString()
{
    wchar_t serial_string[128];
    int ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

void RedragonKumaraController::SetMode(unsigned char mode, unsigned char slot, unsigned char brightness, unsigned char speed)
{
    unsigned char buf[REDRAGON_KUMARA_REPORT_SIZE];

    buf[0x00]   = REDRAGON_KUMARA_REPORT_ID;
    buf[0x01]   = 0xFF;
    buf[0x02]   = 0xFF;
    buf[0x03]   = mode;
    buf[0x04]   = brightness;
    buf[0x05]   = speed;
    buf[0x06]   = slot;
    buf[0x07]   = 0x02;

    int ret = hid_send_feature_report(dev, buf, sizeof(buf));

    if(ret < 0)
    {
        LOG_ERROR("[%s] Failed to set mode 0x%02X", name.c_str(), mode);
    }

    /*-----------------------------------------------------*\
    | The keyboard can reject a report sent right after the |
    | previous one                                          |
    \*-----------------------------------------------------*/
    std::this_thread::sleep_for(4ms);
}
