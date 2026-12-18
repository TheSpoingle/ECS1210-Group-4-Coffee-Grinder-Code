#pragma once

#include "Screen.h"
#include "UI.h"
#include "Images.h"

class Complete : public Screen {
    private:
    static inline UI::Rect DONE_BUTTON_RECT{20, 190, 320 - 40, 40};

    void setupScreen() override {
        Device::clearScreen();
        Device::display.setTextColor(ILI9341_WHITE);
        UI::drawButton(DONE_BUTTON_RECT, 0xEB86, "Done");
        Device::display.drawRGBBitmap(Device::display.width() / 2 - Images::CHECK_WIDTH / 2, 10, Images::CHECK_DATA, Images::CHECK_WIDTH, Images::CHECK_HEIGHT);
        UI::displayCenteredText(UI::Rect(0, 120, Device::display.width(), 40), "Grind Complete");
        Device::display.setTextColor(ILI9341_DARKGREY);
        UI::displayCenteredText(UI::Rect(0, 150, Device::display.width(), 40), "Your coffee is ready");
    }

    void update() override {

    }

    void input(Device::Touch t) override {
        if(DONE_BUTTON_RECT.hasPoint(t)) {
            Renderer::setScreen(ScreenType::GRIND);
        }
    }
};