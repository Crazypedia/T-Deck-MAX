#include "Display.h"
#include "Gdeq031t10Display.h"

#include <Cst816Touch.h>
#include <tactility/check.h>
#include <tactility/device.h>

// TODO(touch): the MAX uses CST328 / CST3530, NOT CST816S. They share the
// vendor but differ in registers/report format, so the Cst816sTouch driver
// will NOT work as-is. This wires it as a placeholder to keep the device
// graph complete; a Cst328Touch esp_lcd_touch driver must be written
// (reference lib/HynTouch in the T-Deck-MAX repo). RST is on XL9555 IO7 and
// must be released in Init.cpp before touch start.
static std::shared_ptr<tt::hal::touch::TouchDevice> createTouch() {
    auto* i2c = device_find_by_name("i2c0");
    check(i2c);
    auto configuration = std::make_unique<Cst816sTouch::Configuration>(
        I2C_NUM_0,
        EPD_NATIVE_WIDTH,
        EPD_NATIVE_HEIGHT,
        true,             // swapXY (landscape)
        false,            // mirrorX
        false,            // mirrorY
        GPIO_NUM_NC,      // reset handled via XL9555 IO7
        TOUCH_PIN_INT
    );
    return std::make_shared<Cst816sTouch>(std::move(configuration));
}

std::shared_ptr<tt::hal::display::DisplayDevice> createDisplay() {
    auto configuration = std::make_unique<Gdeq031t10Display::Configuration>();
    configuration->touch = createTouch();
    return std::make_shared<Gdeq031t10Display>(std::move(configuration));
}
