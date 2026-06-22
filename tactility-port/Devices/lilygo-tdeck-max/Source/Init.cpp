#include "PwmBacklight.h"

#include <Tactility/hal/gps/GpsConfiguration.h>
#include <Tactility/kernel/Kernel.h>
#include <Tactility/kernel/SystemEvents.h>
#include <Tactility/Logger.h>
#include <Tactility/service/gps/GpsService.h>

static const auto LOGGER = tt::Logger("T-Deck-MAX");

// =====================================================================
// XL9555 IO expander (I2C 0x20) gates power to almost every subsystem.
// Bit map from T-Deck-MAX repo lib/TDeckMaxBoard/src/TDeckMaxBoard.h:
//   IO0  6609_EN   HIGH = A7682E modem power
//   IO1  LORA_EN   HIGH = SX1262 power
//   IO2  GPS_EN    HIGH = GPS power
//   IO3  1V8_EN    HIGH = BHI260AP (gyro) power
//   IO4  LORA_SEL  HIGH = internal antenna / LOW = external
//   IO5  MOTOR_EN  HIGH = DRV2605 power
//   IO6  AMPLIFIER HIGH = audio power amp
//   IO7  TOUCH_RST LOW  = reset touch (release => HIGH)
//   IO8  PWRKEY    A7682E POWERKEY
//   IO9  KEY_RST   LOW  = reset keyboard (release => HIGH)
//   IO12 AUDIO_SEL HIGH = A7682E audio / LOW = ES8311
//
// Boot mask: power GPS+LoRa+gyro+motor, internal antenna, ES8311 audio,
// amp+modem off, release touch & keyboard resets.
// =====================================================================
static constexpr uint16_t XL9555_BOOT_MASK =
      (1u << 1)  // LORA_EN
    | (1u << 2)  // GPS_EN
    | (1u << 3)  // 1V8_EN (gyro)
    | (1u << 4)  // LORA_SEL = internal antenna
    | (1u << 5)  // MOTOR_EN
    | (1u << 7)  // TOUCH_RST released
    | (1u << 9); // KEY_RST released

static bool xl9555PowerOnSubsystems() {
    // TODO(xl9555): write XL9555_BOOT_MASK to the expander's output registers
    // over i2c0 (config all as outputs, then set outputs). No XL9555 driver
    // exists in Tactility yet - model a Drivers/XL9555 on Drivers/TCA9534 or
    // Drivers/pi4ioe5v6408. Reference the ExtensionIOXL9555 usage in the
    // T-Deck-MAX repo (examples/factory) for the exact init order.
    LOGGER.warning("XL9555 power-on not implemented (spike stub), mask=0x%04x", XL9555_BOOT_MASK);
    return false; // return true once implemented
}

bool initBoot() {
    LOGGER.info("Boot: powering subsystems via XL9555");
    xl9555PowerOnSubsystems(); // TODO: bail on failure once implemented

    // E-paper front-light on IO41 (PWM). Keyboard backlight is on IO42.
    if (!driver::pwmbacklight::init(GPIO_NUM_41, 30000)) {
        LOGGER.error("Front-light init failed");
    }

    // Configure the internal u-blox MIA-M10Q GPS on uart0 once GPS service is up.
    tt::kernel::subscribeSystemEvent(tt::kernel::SystemEvent::BootSplash, [](tt::kernel::SystemEvent) {
        auto gps = tt::service::gps::findGpsService();
        if (gps == nullptr) return;
        std::vector<tt::hal::gps::GpsConfiguration> existing;
        gps->getGpsConfigurations(existing);
        if (existing.empty()) {
            // TODO: confirm MIA-M10Q default baud (9600 vs 38400) on this board.
            gps->addGpsConfiguration(tt::hal::gps::GpsConfiguration {
                .uartName = "uart0", .baudRate = 38400, .model = tt::hal::gps::GpsModel::UBLOX10
            });
        }
    });

    return true;
}
