#include "Power.h"

#include <EstimatedPower.h>

// Interim: ADC-estimated charge, mirroring lilygo-tdeck.
// TODO(power): the MAX has a real BQ27220 fuel gauge (I2C 0x55) and a
// SY6970 (0x6A) or BQ25896 (0x6B) charger. Prefer a gauge-backed PowerDevice
// using Drivers/BQ27220 for accurate %/voltage/charging state.
std::shared_ptr<tt::hal::power::PowerDevice> createPower() {
    ChargeFromAdcVoltage::Configuration configuration;
    configuration.adcMultiplier = 2.0; // TODO: calibrate against the MAX divider
    return std::make_shared<EstimatedPower>(configuration);
}
