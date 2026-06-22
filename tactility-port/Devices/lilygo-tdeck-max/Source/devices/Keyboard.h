#pragma once

#include <Tca8418.h>
#include <Tactility/hal/keyboard/KeyboardDevice.h>

#include <lvgl.h>
#include <memory>

// KeyboardDevice for the MAX's TCA8418 matrix keyboard (I2C 0x34).
// The Tca8418 driver already exists in Tactility (Drivers/TCA8418); this
// wraps it as an LVGL input device.
//
// TODO(keymap): port the row/col -> character map (incl. ALT/SYM layers)
// from the T-Deck-MAX repo: examples/factory/peri_keypad.cpp and the
// KEYPAD_* defines in examples/factory/peripheral.h.
class TdeckMaxKeyboard final : public tt::hal::keyboard::KeyboardDevice {

public:
    explicit TdeckMaxKeyboard(::Device* i2cController);

    std::string getName() const override { return "TCA8418 Keyboard"; }
    std::string getDescription() const override { return "T-Deck-MAX matrix keyboard"; }

    bool startLvgl(lv_display_t* display) override; // TODO: create lv_indev (KEYPAD), set read_cb
    bool stopLvgl() override;
    bool isAttached() const override { return true; }
    lv_indev_t* getLvglIndev() override { return indev; }

private:
    std::shared_ptr<Tca8418> keyboard;
    lv_indev_t* indev = nullptr;
};
