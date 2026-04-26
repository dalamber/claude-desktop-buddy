# M5StickC Plus2 patch

Branch: `plus2`. Target: get `anthropics/claude-desktop-buddy` running on M5StickC **Plus2** (no AXP192).

## Strategy
Library swap, not a rewrite: `m5stack/M5StickCPlus` → `m5stack/M5Unified`. M5Unified auto-detects Plus vs Plus2 and abstracts AXP192 vs Plus2 GPIO power management behind `M5.Power.*`. Display backend changes from TFT_eSPI to LovyanGFX, so a small typedef shim (`src/plus2_compat.h`) bridges the two API names.

## Files touched

### New
- `src/plus2_compat.h` — typedefs `TFT_eSprite` → `M5Canvas`, `TFT_eSPI` → `LovyanGFX` (common base of M5.Lcd and M5Canvas), `RTC_TimeTypeDef`/`RTC_DateTypeDef` → `m5::rtc_time_t`/`m5::rtc_date_t`

### Modified
- `platformio.ini` — `board = m5stick-c` kept (PIO has no `m5stick-c-plus2` board); added `board_build/upload.flash_size = 8MB`, `board_upload.maximum_size = 8388608`. `lib_deps`: `M5StickCPlus` → `M5Unified ^0.2.0`. Build flag `-DARDUINO_M5Stick_C_Plus2` added.
- `src/main.cpp`:
  - include `M5StickCPlus.h` → `plus2_compat.h`
  - `LED_PIN` 10 → **19** (Plus2 red LED is on GPIO19)
  - `M5.Beep.tone/begin/update` → `M5.Speaker.tone()` + remove the loop's `Beep.update()`
  - `M5.Axp.ScreenBreath(20+lvl*20)` → `M5.Display.setBrightness(60+lvl*40)` (0-255 scale)
  - `M5.Axp.SetLDO2(true/false)` → `M5.Display.wakeup()` / `M5.Display.sleep()`
  - `M5.Axp.PowerOff()` → `M5.Power.powerOff()` (drives GPIO4 LOW)
  - `M5.Axp.GetVBusVoltage() > 4.0f` → `M5.Power.isCharging() != is_discharging`
  - `M5.Axp.GetBatVoltage()*1000` → `M5.Power.getBatteryVoltage()` (already mV)
  - `M5.Axp.GetBatCurrent()` → `M5.Power.getBatteryCurrent()` (returns 0 on Plus2 — no fuel gauge)
  - `M5.Axp.GetTempInAXP192()` → `temperatureRead()` (ESP32 internal)
  - `M5.Axp.GetBtnPress() == 0x02` → `M5.BtnPWR.wasClicked()` ; long-press 6s via `M5.BtnPWR.pressedFor(6000)` → `M5.Power.powerOff()`
  - `M5.Imu.Init()` removed (M5.begin() handles)
  - `M5.Beep.begin()` removed (same)
  - `M5.Rtc.GetTime/GetDate` → `getTime/getDate`; field renames `Hours/Minutes/Seconds/Date/Month/WeekDay` → `hours/minutes/seconds/date/month/weekDay`
  - "M5StickC Plus / ESP32 + AXP192" string → "M5StickC Plus2 / ESP32-PICO-V3-02"
- `src/xfer.h`: same battery/USB swaps (3 sites)
- `src/data.h`: `M5.Rtc.SetTime/SetDate` → `setTime/setDate` and field-by-field assignment for `rtc_date_t`
- `src/buddy.h`: `class TFT_eSPI;` forward → `#include "plus2_compat.h"`
- `src/character.h`: same
- All `src/buddies/*.cpp`, `buddy.cpp`, `character.cpp`, `xfer.h`: `#include <M5StickCPlus.h>` → `#include "plus2_compat.h"` (sed-applied)

## Lines of code
~50 logical lines changed across 23 files. Most files only had the include line swapped.

## Build
- `pio run` ✅ (16.7 s incremental, 70.2% flash, 23.3% RAM)
- `pio run -t upload` ✅ (flashed at /dev/cu.usbserial-5B090183411)

## Behavioral status (TBD with user)
- Bootloader runs, Arduino app reaches `LittleFS.begin()` (logs corrupted-FS error which is expected on a fresh partition; firmware should auto-format on first open).
- Past LittleFS, no further Serial output captured in 30 s — but most loop paths are event-gated, so silence is consistent with normal operation. **Visual screen check pending.**

## Known gaps vs. original on Plus
- Battery current always 0 (Plus2 has no fuel-gauge IC; only voltage-via-ADC). The "charging/full" detector falls back to `isCharging()` rather than current sign.
- Internal temperature comes from ESP32 die rather than AXP192 — slightly different number.
- Long-press power-off latency depends on `M5.BtnPWR.pressedFor(6000)` polling in `loop()`; on Plus, AXP did this in hardware. Effectively identical UX (~6 s).
