/*---------------------------------------------------------*\
| RedragonKumaraControllerDetect.cpp                        |
|                                                           |
|   Detector for Redragon Kumara Elite Pro (K552-KRS)       |
|                                                           |
|   Gustavo Lara (gusdslara)                    27 Nov 2026 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "DetectionManager.h"
#include "RedragonKumaraController.h"
#include "RGBController_RedragonKumara.h"

/*---------------------------------------------------------*\
| Semico vendor ID                                          |
\*---------------------------------------------------------*/
#define REDRAGON_KUMARA_VID                         0x1A2C

/*---------------------------------------------------------*\
| Product ID                                                |
\*---------------------------------------------------------*/
#define REDRAGON_KUMARA_K552_KRS_PID                0x7504

DetectedControllers DetectRedragonKumaraControllers(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;
    hid_device*         dev;

    dev = hid_open_path(info->path);

    if(dev)
    {
        RedragonKumaraController*     controller     = new RedragonKumaraController(dev, *info, name);
        RGBController_RedragonKumara* rgb_controller = new RGBController_RedragonKumara(controller);

        detected_controllers.push_back(rgb_controller);
    }

    return(detected_controllers);
}

REGISTER_HID_DETECTOR_IPU("Redragon Kumara Elite Pro K552-KRS", DetectRedragonKumaraControllers, REDRAGON_KUMARA_VID, REDRAGON_KUMARA_K552_KRS_PID, 1, 0xFF01, 0x01);
