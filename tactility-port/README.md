# T-Deck-MAX → Tactility device port (spike)

A scaffold of a **Tactility** device (`Devices/lilygo-tdeck-max`) so the
T-Deck-MAX can run [Tactility](https://github.com/ByteWelder/Tactility) — an
ESP-IDF app OS (launcher, SDK, SD-loadable apps) — instead of a monolithic
firmware. Built from Tactility's `lilygo-tdeck` template, re-wired to the
T-Deck-MAX pin map (`lib/TDeckMaxBoard/src/TDeckMaxBoard.h`).

> ⚠️ **GPL-3.0** — see `NOTICE.md`. Staged here because this session can't push
> to a Tactility fork; relocate into a Tactility fork's `Devices/` to build.

## Why this is feasible
- Tactility's display HAL supports **monochrome / e-paper** (`ColorFormat::Monochrome`,
  `Drivers/SSD1306`, `Drivers/EPDiyDisplay`, `Devices/m5stack-papers3`).
- Several MAX chips already have Tactility drivers: **TCA8418** (keyboard),
  **BQ27220** (gauge), **BQ25896** (charger), **DRV2605** (motor),
  plus IO-expander precedents (`TCA9534`, `pi4ioe5v6408`).
- `Devices/lilygo-tdeck` is a near-perfect template.

## How to use it
1. Fork `ByteWelder/Tactility`.
2. Copy `Devices/lilygo-tdeck-max/` into the fork's `Devices/`.
3. Write the two missing drivers (see status table), build, flash, iterate.

## Status — what works vs. what's a stub

| Area | File | Status |
| --- | --- | --- |
| Device wiring / pins | `lilygo,tdeck-max.dts`, `device.properties` | ✅ mapped from board header |
| SD card (shared SPI, CS 48) | `devices/Sdcard.cpp` | ✅ verified API, parks EPD+LoRa CS |
| Power (interim ADC) | `devices/Power.cpp` | 🟡 stub; TODO BQ27220 gauge |
| Keyboard (TCA8418) | `devices/Keyboard.cpp` | 🟡 driver wired; TODO keymap + indev |
| Touch | `devices/Display.cpp` | 🟡 CST816S placeholder; **TODO CST328/CST3530 driver** |
| **E-paper display** | `devices/Gdeq031t10Display.cpp` | 🔴 **the spike** — SPI EPD driver, not implemented |
| XL9555 power gating | `Source/Init.cpp` | 🔴 mask defined; **TODO XL9555 driver + I2C writes** |
| GPS / front-light | `Source/Init.cpp` | ✅ verified-API wiring |

## The three real pieces of work (in order)
1. **GDEQ031T10 SPI e-paper `DisplayDriver`** (`Gdeq031t10Display.*`) — *the make-or-break.*
   Translate `lib/GxEPD2` (`GxEPD2_310_GDEQ031T10`) init + partial/full refresh and
   `examples/factory/ui_deckpro_port.cpp` (LVGL flush) into ESP-IDF SPI + LVGL 9
   (`LV_COLOR_FORMAT_I1`). Goal of the spike: render **one frame**.
2. **XL9555 IO-expander driver** (`Drivers/XL9555` in the fork) — gates LoRa/GPS/audio/
   antenna/amp power and touch/keyboard resets. Model on `Drivers/TCA9534`.
3. **CST328/CST3530 touch driver** — `esp_lcd_touch` driver; reference `lib/HynTouch`.

LoRa (RadioLib), modem (TinyGSM), audio (ES8311) come later as Tactility services/apps.

## Reference map (this repo → Tactility)
- Pins/power order: `lib/TDeckMaxBoard/src/TDeckMaxBoard.h`
- E-paper init/refresh: `lib/GxEPD2`, `examples/factory/ui_deckpro_port.cpp`
- Touch protocol: `lib/HynTouch`
- Keymap: `examples/factory/peri_keypad.cpp`, `examples/factory/peripheral.h`
