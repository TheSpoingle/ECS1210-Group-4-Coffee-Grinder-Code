#pragma once

#include <Arduino.h>
#include <string>

#include "Device.h"

class UI {
    public:
    struct Rect {
        int16_t x;
        int16_t y;
        int16_t w;
        int16_t h;

        Rect(int16_t x, int16_t y, int16_t w, int16_t h) : x(x), y(y), w(w), h(h) {}
        Rect() : x(0), y(0), w(0), h(0) {}

        // Check if point is inside or touching this rect
        bool hasPoint(Device::Touch touch) {
            return touch.x >= x && touch.x <= (x + w) && touch.y >= y && touch.y <= (y + h);
        }
    };

    static void drawButton(const Rect &rect, uint16_t color, String text);
    static void displayCenteredText(const Rect &rect, String text);
};