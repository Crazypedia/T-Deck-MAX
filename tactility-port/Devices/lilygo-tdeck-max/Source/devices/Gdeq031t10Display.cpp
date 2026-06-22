// SKELETON / SPIKE - see Gdeq031t10Display.h header for the full plan.
// Every method below is a stub with the porting steps called out. The goal
// of the spike is to make start()/startLvgl()/flush render ONE frame.

#include "Gdeq031t10Display.h"

#include <Tactility/Logger.h>

static const auto LOGGER = tt::Logger("GDEQ031T10");

// ---------------------------------------------------------------------
// Monochrome display driver: the single required entry point is drawBitmap.
// For e-paper, drawBitmap() pushes a 1bpp region to the panel (partial
// refresh), with full refresh handled via requestFullRefresh().
// ---------------------------------------------------------------------
namespace {

class Gdeq031t10Driver final : public tt::hal::display::DisplayDriver {
public:
    Gdeq031t10Driver(uint16_t w, uint16_t h) : width(w), height(h) {}

    tt::hal::display::ColorFormat getColorFormat() const override {
        return tt::hal::display::ColorFormat::Monochrome; // 1bpp
    }
    uint16_t getPixelWidth() const override { return width; }
    uint16_t getPixelHeight() const override { return height; }

    bool drawBitmap(int xStart, int yStart, int xEnd, int yEnd, const void* pixelData) override {
        // TODO: pack pixelData into the panel's 1bpp RAM window [xStart,yStart]-[xEnd,yEnd]
        //       and trigger a partial (or full, if pending) refresh.
        //       Reference: GxEPD2_310_GDEQ031T10::writeImagePart + refresh.
        (void)xStart; (void)yStart; (void)xEnd; (void)yEnd; (void)pixelData;
        LOGGER.warning("drawBitmap not implemented (spike stub)");
        return false;
    }

private:
    uint16_t width;
    uint16_t height;
};

} // namespace

bool Gdeq031t10Display::start() {
    // TODO: configure SPI device on configuration->spiHost (CS/DC/RST/BUSY),
    //       run the GDEQ031T10 power-on + LUT init, do one full clear.
    LOGGER.warning("start() not implemented (spike stub)");
    return false;
}

bool Gdeq031t10Display::stop() {
    // TODO: deep-sleep the panel, free SPI device.
    return true;
}

void Gdeq031t10Display::requestFullRefresh() {
    fullRefreshPending = true;
}

bool Gdeq031t10Display::startLvgl() {
    // TODO:
    //   lvglDisplay = lv_display_create(width, height);
    //   lv_display_set_color_format(lvglDisplay, LV_COLOR_FORMAT_I1); // 1bpp
    //   allocate 1bpp draw buffer(s); lv_display_set_buffers(...);
    //   lv_display_set_flush_cb(lvglDisplay, <coalesce -> drawBitmap + refresh>);
    LOGGER.warning("startLvgl() not implemented (spike stub)");
    return false;
}

bool Gdeq031t10Display::stopLvgl() {
    if (lvglDisplay) { lv_display_delete(lvglDisplay); lvglDisplay = nullptr; }
    return true;
}

std::shared_ptr<tt::hal::display::DisplayDriver> Gdeq031t10Display::getDisplayDriver() {
    return std::make_shared<Gdeq031t10Driver>(configuration->widthPixels, configuration->heightPixels);
}
