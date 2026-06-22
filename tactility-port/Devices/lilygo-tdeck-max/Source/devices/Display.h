#pragma once

#include <Tactility/hal/display/DisplayDevice.h>
#include <driver/gpio.h>
#include <driver/spi_common.h>

// GDEQ031T10 e-paper on the shared SPI bus (spi0 / SPI2_HOST).
// Pins from T-Deck-MAX repo: lib/TDeckMaxBoard/src/TDeckMaxBoard.h
constexpr auto EPD_SPI_HOST = SPI2_HOST;
constexpr auto EPD_PIN_CS = GPIO_NUM_34;
constexpr auto EPD_PIN_DC = GPIO_NUM_35;
constexpr auto EPD_PIN_RST = GPIO_NUM_9;
constexpr auto EPD_PIN_BUSY = GPIO_NUM_37;
constexpr auto EPD_PIN_BL = GPIO_NUM_41; // front-light (PWM)

// Native panel is 240(W) x 320(H); UI is used in landscape (swap -> 320x240).
constexpr auto EPD_NATIVE_WIDTH = 240;
constexpr auto EPD_NATIVE_HEIGHT = 320;

// CST328/CST3530 touch (I2C 0x1A). INT is a native GPIO; RST is on XL9555 IO7.
constexpr auto TOUCH_PIN_INT = GPIO_NUM_12;

std::shared_ptr<tt::hal::display::DisplayDevice> createDisplay();
