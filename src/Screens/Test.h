#pragma once

#include "Screen.h"

#include "Device.h"
#include "Renderer.h"

#include "UI.h"

class Test : public Screen {
    void setupScreen() override {
        Device::display.fillScreen(ILI9341_BLACK);
        Device::display.setTextColor(ILI9341_WHITE);
        Device::display.setCursor(10, 20);
        Device::display.println("Touch the screen");
        UI::drawButton(UI::Rect(10, 10, 100, 30), ILI9341_CYAN, "BUTTON");
    }

    void update() override {
        delay(1000);
        Device::clearScreen();
        uint16_t x = rand() % 70;
        uint16_t y = rand() % 160;
        uint16_t w = rand() % 100 + 100;
        uint16_t h = rand() % 30 + 60;
        // UI::drawButton(UI::Rect(10, 10, 100, 30), 10, ILI9341_CYAN, "BUTTON");
        UI::drawButton(UI::Rect(x, y, w, h), ILI9341_CYAN, "BUTTON\nWITH\nLINES");
    }

    void input(Device::Touch t) override {
        Renderer::setScreen(ScreenType::GRIND);
    }
};