/*---------------------------------------------------------*\
| RGBController_RedragonKumara.cpp                          |
|                                                           |
|   RGBController for Redragon Kumara Elite Pro (K552-KRS)  |
|                                                           |
|   Gustavo Lara (gusdslara)                    27 Nov 2026 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "RGBController_RedragonKumara.h"

/**------------------------------------------------------------------*\
    @name Redragon Kumara Elite Pro
    @category Keyboard
    @type USB
    @save :x:
    @direct :x:
    @effects :white_check_mark:
    @detectors DetectRedragonKumaraControllers
    @comment The LEDs have fixed colors, so only the brightness
        and speed of the hardware effects can be changed.
\*-------------------------------------------------------------------*/

struct redragon_kumara_mode
{
    const char*     name;
    unsigned char   value;
    unsigned char   slot;
    unsigned int    flags;
};

/*---------------------------------------------------------*\
| Modes, in the same order as the modes vector              |
\*---------------------------------------------------------*/
static const redragon_kumara_mode redragon_kumara_modes[] =
{
    { "Static",                   REDRAGON_KUMARA_MODE_STATIC,             REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS                       },
    { "Rainbow Static",           REDRAGON_KUMARA_MODE_RAINBOW_STATIC,     REDRAGON_KUMARA_SLOT_NONE,   0                                              },
    { "Breathing",                REDRAGON_KUMARA_MODE_BREATHING,          REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Press and Destroy",        REDRAGON_KUMARA_MODE_PRESS_AND_DESTROY,  REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Neon Stream",              REDRAGON_KUMARA_MODE_NEON_STREAM,        REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Streamer",                 REDRAGON_KUMARA_MODE_STREAMER,           REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Flowing Light and Color",  REDRAGON_KUMARA_MODE_FLOWING,            REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Dripping Ripples",         REDRAGON_KUMARA_MODE_DRIPPING_RIPPLES,   REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Brilliant Point",          REDRAGON_KUMARA_MODE_BRILLIANT_POINT,    REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Flash Away",               REDRAGON_KUMARA_MODE_FLASH_AWAY,         REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Shadow Disappear",         REDRAGON_KUMARA_MODE_SHADOW_DISAPPEAR,   REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Ripples Shining",          REDRAGON_KUMARA_MODE_RIPPLES_SHINING,    REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Rich and Honored",         REDRAGON_KUMARA_MODE_RICH_AND_HONORED,   REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Marquee",                  REDRAGON_KUMARA_MODE_MARQUEE,            REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Rotating Storm",           REDRAGON_KUMARA_MODE_ROTATING_STORM,     REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Serpentine Horse Race",    REDRAGON_KUMARA_MODE_SERPENTINE,         REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Stars Twinkle",            REDRAGON_KUMARA_MODE_STARS_TWINKLE,      REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Retro Snake",              REDRAGON_KUMARA_MODE_RETRO_SNAKE,        REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Diagonal Transformation",  REDRAGON_KUMARA_MODE_DIAGONAL,           REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "Sine Wave",                REDRAGON_KUMARA_MODE_SINE_WAVE,          REDRAGON_KUMARA_SLOT_NONE,   MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_SPEED },
    { "WASD",                     REDRAGON_KUMARA_MODE_CUSTOM,             REDRAGON_KUMARA_SLOT_WASD,   MODE_FLAG_HAS_BRIGHTNESS                       },
    { "Off",                      REDRAGON_KUMARA_MODE_CUSTOM,             REDRAGON_KUMARA_SLOT_EMPTY,  0                                              },
};

#define REDRAGON_KUMARA_MODE_COUNT  (sizeof(redragon_kumara_modes) / sizeof(redragon_kumara_modes[0]))

RGBController_RedragonKumara::RGBController_RedragonKumara(RedragonKumaraController* controller_ptr)
{
    controller  = controller_ptr;

    name        = controller->GetNameString();
    vendor      = "Redragon";
    type        = DEVICE_TYPE_KEYBOARD;
    description = "Redragon Kumara Keyboard Device";
    location    = controller->GetDeviceLocation();
    serial      = controller->GetSerialString();

    for(unsigned int mode_idx = 0; mode_idx < REDRAGON_KUMARA_MODE_COUNT; mode_idx++)
    {
        mode new_mode;

        new_mode.name               = redragon_kumara_modes[mode_idx].name;
        new_mode.value              = redragon_kumara_modes[mode_idx].value;
        new_mode.flags              = redragon_kumara_modes[mode_idx].flags;
        new_mode.color_mode         = MODE_COLORS_NONE;

        if(new_mode.flags & MODE_FLAG_HAS_BRIGHTNESS)
        {
            new_mode.brightness_min = REDRAGON_KUMARA_BRIGHTNESS_MIN;
            new_mode.brightness_max = REDRAGON_KUMARA_BRIGHTNESS_MAX;
            new_mode.brightness     = REDRAGON_KUMARA_BRIGHTNESS_MAX;
        }

        if(new_mode.flags & MODE_FLAG_HAS_SPEED)
        {
            new_mode.speed_min      = REDRAGON_KUMARA_SPEED_MIN;
            new_mode.speed_max      = REDRAGON_KUMARA_SPEED_MAX;
            new_mode.speed          = REDRAGON_KUMARA_SPEED_DEFAULT;
        }

        modes.push_back(new_mode);
    }

    /*-----------------------------------------------------*\
    | The LED colors cannot be changed, so this device has  |
    | no zones or LEDs                                      |
    \*-----------------------------------------------------*/
}

RGBController_RedragonKumara::~RGBController_RedragonKumara()
{
    Shutdown();

    delete controller;
}

void RGBController_RedragonKumara::DeviceUpdateMode()
{
    unsigned char slot          = redragon_kumara_modes[active_mode].slot;
    unsigned char brightness    = REDRAGON_KUMARA_BRIGHTNESS_MAX;
    unsigned char speed         = REDRAGON_KUMARA_SPEED_DEFAULT;

    if(modes[active_mode].flags & MODE_FLAG_HAS_BRIGHTNESS)
    {
        brightness  = (unsigned char)modes[active_mode].brightness;
    }

    if(modes[active_mode].flags & MODE_FLAG_HAS_SPEED)
    {
        speed       = (unsigned char)modes[active_mode].speed;
    }

    controller->SetMode((unsigned char)modes[active_mode].value, slot, brightness, speed);
}
