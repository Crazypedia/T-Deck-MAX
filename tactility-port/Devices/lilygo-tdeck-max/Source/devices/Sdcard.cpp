#include "Sdcard.h"

#include <tactility/device.h>

#include <Tactility/lvgl/LvglSync.h>
#include <Tactility/hal/sdcard/SpiSdCardDevice.h>

using tt::hal::sdcard::SpiSdCardDevice;

// Shared SPI bus chip-selects (TDeckMaxBoard.h)
constexpr auto SDCARD_PIN_CS = GPIO_NUM_48;
constexpr auto EPD_PIN_CS = GPIO_NUM_34;
constexpr auto LORA_PIN_CS = GPIO_NUM_3;

std::shared_ptr<SdCardDevice> createSdCard() {
    auto configuration = std::make_unique<SpiSdCardDevice::Config>(
        SDCARD_PIN_CS,
        GPIO_NUM_NC,
        GPIO_NUM_NC,
        GPIO_NUM_NC,
        SdCardDevice::MountBehaviour::AtBoot,
        tt::lvgl::getSyncLock(),
        std::vector {
            EPD_PIN_CS,   // park the e-paper CS during SD transactions
            LORA_PIN_CS   // park the LoRa CS too
        }
    );

    ::Device* spiController = device_find_by_name("spi0");
    check(spiController != nullptr, "spi0 not found");
    return std::make_shared<SpiSdCardDevice>(std::move(configuration), spiController);
}
