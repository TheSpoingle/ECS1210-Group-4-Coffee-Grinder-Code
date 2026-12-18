#pragma once

#include "Screen.h"
#include "UI.h"
#include "Images.h"

class Grind : public Screen {
    private:
    // UI element constants
    static inline UI::Rect SHORT_BUTTON_RECT  {static_cast<int16_t>(Device::display.height() * (1.0 / 3.0 + -1.0 / 3.25)), 40, static_cast<int16_t>(Device::display.height() * 1.0 / 3.5), 60};
    static inline UI::Rect MEDIUM_BUTTON_RECT {static_cast<int16_t>(Device::display.height() * (2.0 / 3.0 + -1.0 / 3.25)), 40, static_cast<int16_t>(Device::display.height() * 1.0 / 3.5), 60};
    static inline UI::Rect LONG_BUTTON_RECT   {static_cast<int16_t>(Device::display.height() * (3.0 / 3.0 + -1.0 / 3.25)), 40, static_cast<int16_t>(Device::display.height() * 1.0 / 3.5), 60};
    static inline UI::Rect START_GRINDING_BUTTON_RECT{10, 110, 320 - 20, 40};
    static inline UI::Rect CUSTOM_TIME_BUTTON_RECT{20, 190, 320 - 40, 40};
    static inline int TIMES[3] = {
        10,
        20,
        30
    };
    static inline std::string LABELS[3] = {
        "Short\n10s",
        "Medium\n20s",
        "Long\n30s"
    };
    static inline uint16_t COLORS[3] = {
        0xF550,
        0xC262,
        0x81A1
    };
    static inline UI::Rect BUTTONS[3] = {
        SHORT_BUTTON_RECT,
        MEDIUM_BUTTON_RECT,
        LONG_BUTTON_RECT
    };

    int selectedIndex = -1;

    void setupScreen() override {
        Device::clearScreen();
        Device::display.setTextColor(ILI9341_WHITE);
        UI::displayCenteredText(UI::Rect(0, 0, Device::display.width(), 40), "Select A Grind Time");
        Device::display.setTextColor(ILI9341_BLACK);
        for(int i = 0; i < 3; i++) {
            drawButton(i);
        }
        drawStartButton();
        Device::display.setTextColor(ILI9341_DARKGREY);
        UI::displayCenteredText(UI::Rect(0, 150, Device::display.width(), 40), "OR");
        Device::display.setTextColor(ILI9341_BLACK);
        UI::drawButton(CUSTOM_TIME_BUTTON_RECT, ILI9341_LIGHTGREY, "Set Custom Time");
    }
    
    // ----- Button helpers
    void drawButton(int index) {
        Device::display.setTextColor((selectedIndex == index) ? ILI9341_GREEN : ILI9341_BLACK);
        UI::drawButton(BUTTONS[index], (selectedIndex == index) ? ILI9341_WHITE : COLORS[index], String(LABELS[index].c_str()));
        // Device::display.drawRGBBitmap(BUTTONS[index].w / 2 + BUTTONS[index].x - Images::BEANS_WIDTH / 2, BUTTONS[index].y + 40, Images::BEANS_DATA, Images::BEANS_WIDTH, Images::BEANS_HEIGHT);
    }
    
    void drawStartButton() {
        Device::display.setTextColor(ILI9341_BLACK);
        UI::drawButton(START_GRINDING_BUTTON_RECT, (selectedIndex != -1) ? 0xEB86 : ILI9341_DARKGREY, "Start Grinding");
    }
    // ----- End button helpers

    void update() override { }

    void input(Device::Touch t) override {
        // Check if time button pressed
        for(int i = 0; i < 3; i++) {
            if(BUTTONS[i].hasPoint(t)) {
                int oldSelectedIndex = selectedIndex;
                selectedIndex = i;
                drawButton(oldSelectedIndex);
                drawButton(i);
                if(oldSelectedIndex == -1) {
                    drawStartButton();
                }
            }
        }
        // Check if start button pressed
        if(START_GRINDING_BUTTON_RECT.hasPoint(t)) {
            if(selectedIndex != -1) {
                Device::grindTimeRemaining = TIMES[selectedIndex] * 1000;
                Renderer::setScreen(ScreenType::GRINDING);
            }
        }
        // Check if custom time button pressed
        if(CUSTOM_TIME_BUTTON_RECT.hasPoint(t)) {
            Renderer::setScreen(ScreenType::GRIND_ADVANCED);
        }
    }
};