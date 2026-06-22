file(GLOB_RECURSE SOURCE_FILES Source/*.c*)

# NOTE: this device adds two drivers that do not yet exist upstream:
#   - Gdeq031t10  (SPI e-paper display, monochrome)  -> currently a local stub in Source/devices
#   - Xl9555      (I2C IO expander, gates subsystem power) -> referenced from Init.cpp (TODO)
# Existing Tactility drivers reused: TCA8418 (keyboard), BQ27220 (gauge),
# DRV2605 (motor), PwmBacklight, EstimatedPower.
idf_component_register(
    SRCS ${SOURCE_FILES}
    INCLUDE_DIRS "Source"
    REQUIRES Tactility EspLcdCompat TCA8418 BQ27220 DRV2605 PwmBacklight EstimatedPower driver
)
