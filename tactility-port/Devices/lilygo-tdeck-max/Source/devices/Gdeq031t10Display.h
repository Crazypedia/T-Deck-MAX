#pragma once

// =====================================================================
// SKELETON / SPIKE - NOT YET FUNCTIONAL
// ---------------------------------------------------------------------
// GDEQ031T10 is a 320x240 1bpp SPI e-paper panel. Tactility's only
// e-paper driver (Drivers/EPDiyDisplay) targets *parallel* EPDs, so this
// SPI panel needs its own DisplayDevice + monochrome DisplayDriver.
//
// Translate the working init + (partial/full) refresh waveform sequences
// from the T-Deck-MAX Arduino firmware:
//   - examples/factory/ui_deckpro_port.cpp   (LVGL 8.3 flush -> GxEPD2)
//   - lib/GxEPD2  (GxEPD2_310_GDEQ031T10 init, _writeImage, refresh)
// into ESP-IDF SPI (driver/spi_master) + LVGL 9 flush here.
//
// Refresh strategy (the crux):
//   - LVGL flush dirty-rects -> accumulate into a 1bpp framebuffer.
//   - Partial refresh for incremental UI; periodic full refresh to clear
//     ghosting (see requestFullRefresh()).
//   - e-paper updates are slow (~0.3s partial / ~2s full); throttle and
//     coalesce flushes. Tactility tolerates slow displays (cf. SSD1306).
// =====================================================================

#include "Display.h"

#include <Tactility/hal/display/DisplayDevice.h>
#include <Tactility/hal/display/DisplayDriver.h>
#include <Tactility/hal/touch/TouchDevice.h>

#include <lvgl.h>
#include <memory>

class Gdeq031t10Display final : public tt::hal::display::DisplayDevice {

public:

    class Configuration {
    public:
        gpio_num_t pinCs = EPD_PIN_CS;
        gpio_num_t pinDc = EPD_PIN_DC;
        gpio_num_t pinReset = EPD_PIN_RST;
        gpio_num_t pinBusy = EPD_PIN_BUSY;
        spi_host_device_t spiHost = EPD_SPI_HOST;
        uint16_t widthPixels = 320;  // landscape
        uint16_t heightPixels = 240;
        std::shared_ptr<tt::hal::touch::TouchDevice> touch;
    };

    explicit Gdeq031t10Display(std::unique_ptr<Configuration> config) : configuration(std::move(config)) {}

    // --- DisplayDevice ---
    std::string getName() const override { return "GDEQ031T10"; }
    std::string getDescription() const override { return "GDEQ031T10 320x240 SPI e-paper"; }

    bool start() override;                 // TODO: SPI init + panel power-on sequence
    bool stop() override;                  // TODO

    void requestFullRefresh() override;    // TODO: flag next flush as full refresh (clear ghosting)

    std::shared_ptr<tt::hal::touch::TouchDevice> getTouchDevice() override { return configuration->touch; }

    bool supportsLvgl() const override { return true; }
    bool startLvgl() override;             // TODO: create lv_display, set 1bpp buffers + flush cb
    bool stopLvgl() override;              // TODO
    lv_display_t* getLvglDisplay() const override { return lvglDisplay; }

    bool supportsDisplayDriver() const override { return true; }
    std::shared_ptr<tt::hal::display::DisplayDriver> getDisplayDriver() override; // monochrome drawBitmap()

private:
    std::unique_ptr<Configuration> configuration;
    lv_display_t* lvglDisplay = nullptr;
    bool fullRefreshPending = true;        // first frame is always a full refresh
};
