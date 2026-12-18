#pragma once

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>

#include <Fonts/FreeSerif12pt7b.h>

namespace Device {
    // Pinout
    constexpr uint8_t RELAY_PIN = 0;

    constexpr uint8_t TFT_CS  = 13;
    constexpr uint8_t TFT_DC  = 14;
    constexpr uint8_t TFT_RST = 12;

    constexpr uint8_t TOUCH_CS  = 15;
    constexpr uint8_t TOUCH_IRQ = 20;

    // Device interfaces
    extern Adafruit_ILI9341 display;
    extern XPT2046_Touchscreen touch;

    extern int grindTimeRemaining;

    // Touch data
    struct Touch {
        int16_t x;
        int16_t y;
        int16_t z;

        Touch(int16_t x, int16_t y, int16_t z): x(x), y(y), z(z) {}
    };

    // Setup interfaces
    void setupDevice();
    void setRelay(bool active);
    void clearScreen();
    Touch* getTouch();
}