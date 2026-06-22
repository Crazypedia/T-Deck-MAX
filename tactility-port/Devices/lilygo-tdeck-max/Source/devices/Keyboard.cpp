// SKELETON / SPIKE - wires the existing Tca8418 driver into an LVGL indev.
#include "Keyboard.h"

#include <Tactility/Logger.h>

static const auto LOGGER = tt::Logger("Keyboard");

// MAX keyboard matrix dimensions (TCA8418). TODO: confirm against hardware.
constexpr uint8_t KB_ROWS = 4;
constexpr uint8_t KB_COLS = 10;

TdeckMaxKeyboard::TdeckMaxKeyboard(::Device* i2cController) {
    keyboard = std::make_shared<Tca8418>(i2cController);
}

bool TdeckMaxKeyboard::startLvgl(lv_display_t* display) {
    keyboard->init(KB_ROWS, KB_COLS);
    // TODO:
    //   indev = lv_indev_create();
    //   lv_indev_set_type(indev, LV_INDEV_TYPE_KEYPAD);
    //   lv_indev_set_display(indev, display);
    //   lv_indev_set_read_cb(indev, <poll Tca8418::update()/get_key_event(),
    //                                 map row/col -> ASCII via the MAX keymap>);
    LOGGER.warning("startLvgl() keymap not implemented (spike stub)");
    return false;
}

bool TdeckMaxKeyboard::stopLvgl() {
    if (indev) { lv_indev_delete(indev); indev = nullptr; }
    return true;
}
