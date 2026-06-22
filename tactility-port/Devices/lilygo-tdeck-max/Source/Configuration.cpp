#include "devices/Display.h"
#include "devices/Keyboard.h"
#include "devices/Power.h"
#include "devices/Sdcard.h"

#include <Tactility/hal/Configuration.h>
#include <tactility/check.h>
#include <tactility/device.h>

bool initBoot();

using namespace tt::hal;

static std::vector<std::shared_ptr<tt::hal::Device>> createDevices() {
    auto* i2c_internal = device_find_by_name("i2c0");
    check(i2c_internal);
    return {
        createPower(),
        createDisplay(),
        std::make_shared<TdeckMaxKeyboard>(i2c_internal),
        createSdCard()
    };
}

extern const Configuration hardwareConfiguration = {
    .initBoot = initBoot,
    .createDevices = createDevices
};
