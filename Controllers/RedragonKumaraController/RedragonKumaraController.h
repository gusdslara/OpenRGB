/*---------------------------------------------------------*\
| RedragonKumaraController.h                                |
|                                                           |
|   Driver for Redragon Kumara Elite Pro (K552-KRS)         |
|                                                           |
|   Gustavo Lara (gusdslara)                    27 Nov 2026 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <hidapi.h>

/*---------------------------------------------------------*\
| Firmware modes                                            |
\*---------------------------------------------------------*/
enum
{
    REDRAGON_KUMARA_MODE_STATIC                 = 0x00,
    REDRAGON_KUMARA_MODE_CUSTOM                 = 0x01,
    REDRAGON_KUMARA_MODE_BREATHING              = 0x02,
    REDRAGON_KUMARA_MODE_PRESS_AND_DESTROY      = 0x03,
    REDRAGON_KUMARA_MODE_NEON_STREAM            = 0x04,
    REDRAGON_KUMARA_MODE_STREAMER               = 0x05,
    REDRAGON_KUMARA_MODE_FLOWING                = 0x06,
    REDRAGON_KUMARA_MODE_DRIPPING_RIPPLES       = 0x07,
    REDRAGON_KUMARA_MODE_BRILLIANT_POINT        = 0x08,
    REDRAGON_KUMARA_MODE_FLASH_AWAY             = 0x09,
    REDRAGON_KUMARA_MODE_SHADOW_DISAPPEAR       = 0x0A,
    REDRAGON_KUMARA_MODE_RIPPLES_SHINING        = 0x0B,
    REDRAGON_KUMARA_MODE_RICH_AND_HONORED       = 0x0C,
    REDRAGON_KUMARA_MODE_MARQUEE                = 0x0D,
    REDRAGON_KUMARA_MODE_ROTATING_STORM         = 0x0E,
    REDRAGON_KUMARA_MODE_SERPENTINE             = 0x0F,
    REDRAGON_KUMARA_MODE_STARS_TWINKLE          = 0x10,
    REDRAGON_KUMARA_MODE_RETRO_SNAKE            = 0x11,
    REDRAGON_KUMARA_MODE_DIAGONAL               = 0x12,
    REDRAGON_KUMARA_MODE_SINE_WAVE              = 0x13,
    REDRAGON_KUMARA_MODE_RAINBOW_STATIC         = 0x14,
};

/*---------------------------------------------------------*\
| Slots of the Custom mode: slot 1 is empty, which turns    |
| the LEDs off, and slot 2 lights WASD and the arrow keys   |
\*---------------------------------------------------------*/
enum
{
    REDRAGON_KUMARA_SLOT_NONE                   = 0x00,
    REDRAGON_KUMARA_SLOT_EMPTY                  = 0x01,
    REDRAGON_KUMARA_SLOT_WASD                   = 0x02,
};

#define REDRAGON_KUMARA_BRIGHTNESS_MIN          0x00
#define REDRAGON_KUMARA_BRIGHTNESS_MAX          0x04
#define REDRAGON_KUMARA_SPEED_MIN               0x00
#define REDRAGON_KUMARA_SPEED_DEFAULT           0x03
#define REDRAGON_KUMARA_SPEED_MAX               0x04

class RedragonKumaraController
{
public:
    RedragonKumaraController(hid_device* dev_handle, const hid_device_info& info, std::string dev_name);
    ~RedragonKumaraController();

    std::string GetDeviceLocation();
    std::string GetNameString();
    std::string GetSerialString();

    void        SetMode(unsigned char mode, unsigned char slot, unsigned char brightness, unsigned char speed);

private:
    hid_device* dev;
    std::string location;
    std::string name;
};
