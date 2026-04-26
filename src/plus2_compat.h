#pragma once
// PLUS2: Compatibility shim mapping M5StickCPlus (TFT_eSPI-based) types
// onto M5Unified's LovyanGFX equivalents. Lets the rest of the codebase
// keep using TFT_eSprite / TFT_eSPI while drawing through LGFX.
#include <M5Unified.h>

typedef M5Canvas             TFT_eSprite;   // sprite (off-screen buffer)
typedef m5gfx::LovyanGFX     TFT_eSPI;      // common base of M5.Lcd AND M5Canvas
typedef m5::rtc_time_t       RTC_TimeTypeDef;  // PLUS2: alias to M5Unified RTC structs
typedef m5::rtc_date_t       RTC_DateTypeDef;

// LovyanGFX colors are 0xRRGGBB; the original code used TFT_eSPI's
// 16-bit names. M5Unified provides these constants too, but the
// M5StickCPlus header redefined some — define the few we actually use.
#ifndef GREEN
#define GREEN  0x07E0
#endif
#ifndef RED
#define RED    0xF800
#endif
#ifndef BLACK
#define BLACK  0x0000
#endif
#ifndef WHITE
#define WHITE  0xFFFF
#endif
