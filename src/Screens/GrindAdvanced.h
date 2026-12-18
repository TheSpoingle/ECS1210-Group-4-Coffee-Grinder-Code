#pragma once

#include "Screen.h"
#include "UI.h"
#include "Images.h"

class GrindAdvanced : public Screen {
    private:
    static inline UI::Rect TIME_BAR_RECT{70, 60, 320 - 130, 40};
    static inline UI::Rect DECREMENT_BUTTON_RECT{15, 55, 50, 50};
    static inline UI::Rect INCREMENT_BUTTON_RECT{320 - 55, 55, 50, 50};
    static inline UI::Rect START_GRINDING_BUTTON_RECT{10, 130, 320 - 20, 40};
    static inline UI::Rect BACK_BUTTON_RECT{20, 190, 320 - 40, 40};

    int grindTime = 20;

    void setupScreen() override {
        Device::clearScreen();
        Device::display.setTextColor(ILI9341_WHITE);
        UI::displayCenteredText(UI::Rect(0, 0, Device::display.width(), 40), "Set Grind Time");
        Device::display.setTextColor(ILI9341_BLACK);
        UI::drawButton(START_GRINDING_BUTTON_RECT, 0xEB86, "Start Grinding");
        UI::drawButton(BACK_BUTTON_RECT, ILI9341_LIGHTGREY, "Back");
        Device::display.setTextColor(ILI9341_BLACK);
        updateTimeBar();
        Device::display.setTextSize(2);
        UI::drawButton(DECREMENT_BUTTON_RECT, ILI9341_DARKGREY, "\n\n-\n");
        UI::drawButton(INCREMENT_BUTTON_RECT, ILI9341_DARKGREY, "\n+\n");
        Device::display.setTextSize(1);
    }

    void updateTimeBar() {
        UI::drawButton(TIME_BAR_RECT, ILI9341_LIGHTGREY, String(grindTime) + " sec");
    }

    void update() override {

    }

    void input(Device::Touch t) override {
        if(START_GRINDING_BUTTON_RECT.hasPoint(t)) {
            Device::grindTimeRemaining = grindTime * 1000;
            Renderer::setScreen(ScreenType::GRINDING);
        }
        if(BACK_BUTTON_RECT.hasPoint(t)) {
            Renderer::setScreen(ScreenType::GRIND);
        }
        if(DECREMENT_BUTTON_RECT.hasPoint(t)) {
            grindTime = max(5, grindTime - 1);
            updateTimeBar();
            delay(100);
        }
        if(INCREMENT_BUTTON_RECT.hasPoint(t)) {
            grindTime = min(60, grindTime + 1);
            updateTimeBar();
            delay(100);
        }
    }
};