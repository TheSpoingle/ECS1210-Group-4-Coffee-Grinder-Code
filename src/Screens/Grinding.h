#pragma once

#include <string>

#include "Screen.h"
#include "UI.h"
#include "Images.h"

class Grinding : public Screen {
    private:
    static const int UPDATE_INTERVAL = 50;
    static inline UI::Rect PROGRESS_BAR_RECT{10, 50, 320 - 20, 20};
    static inline UI::Rect SECONDS_REMAINING_RECT{10, 80, 320 - 20, 40};
    static inline UI::Rect MESSAGE_RECT{10, 140, 320 - 20, 40};
    static inline UI::Rect CANCEL_BUTTON_RECT{20, 190, 320 - 40, 40};

    int totalTime = 0;
    int lastSeconds = 0;
    int timeSinceLastGrindingUpdate = 500;
    int grindingIndicatorPhase = 0;

    void setupScreen() override {
        Device::clearScreen();
        updateGrindingIndicator();
        drawBaseProgressBar();
        totalTime = Device::grindTimeRemaining;
        lastSeconds = (totalTime - 1) / 1000;
        updateSecondsRemaining();
        Device::display.setTextColor(ILI9341_DARKGREY);
        UI::displayCenteredText(MESSAGE_RECT, "Keep the lid closed.");
        Device::display.setTextColor(ILI9341_BLACK);
        UI::drawButton(CANCEL_BUTTON_RECT, ILI9341_DARKGREY, "Cancel");

        Device::setRelay(true);
    }

    void updateGrindingIndicator() {
        Device::display.setTextColor(ILI9341_WHITE);
        String indicator = "";
        for(int i = 0; i <= grindingIndicatorPhase; i++) {
            indicator += ".";
        }
        Device::display.fillRect(0, 0, Device::display.width(), 40, ILI9341_BLACK);
        UI::displayCenteredText(UI::Rect(0, 0, Device::display.width(), 40), "Grinding" + indicator);
    }

    void drawBaseProgressBar() {
        // UI::drawButton(PROGRESS_BAR_RECT, ILI9341_DARKGREY, "");
        Device::display.fillRect(PROGRESS_BAR_RECT.x, PROGRESS_BAR_RECT.y, PROGRESS_BAR_RECT.w, PROGRESS_BAR_RECT.h, ILI9341_DARKGREY);
    }
    
    void updateProgressBar() {
        double progressFac = (totalTime - Device::grindTimeRemaining) / double(totalTime);
        // bool willObscureCorners = int(progressFac * PROGRESS_BAR_RECT.w) <= 20;
        // if(willObscureCorners) {
        //     UI::drawButton(UI::Rect(PROGRESS_BAR_RECT.x, PROGRESS_BAR_RECT.y, 20, PROGRESS_BAR_RECT.h), ILI9341_GREEN, "");
        //     Device::display.fillRect(PROGRESS_BAR_RECT.x + static_cast<int16_t>(PROGRESS_BAR_RECT.w * progressFac), PROGRESS_BAR_RECT.y, 40, PROGRESS_BAR_RECT.h, ILI9341_DARKGREY);
        //     drawBaseProgressBar();
        // } else {
        //     UI::drawButton(UI::Rect(PROGRESS_BAR_RECT.x, PROGRESS_BAR_RECT.y, static_cast<int16_t>(PROGRESS_BAR_RECT.w * progressFac), PROGRESS_BAR_RECT.h), ILI9341_GREEN, "");
        // }
        Device::display.fillRect(PROGRESS_BAR_RECT.x, PROGRESS_BAR_RECT.y, static_cast<int16_t>(PROGRESS_BAR_RECT.w * progressFac), PROGRESS_BAR_RECT.h, ILI9341_GREEN);
    }
    
    void updateSecondsRemaining() {
        Device::display.setTextColor(ILI9341_WHITE);
        UI::drawButton(SECONDS_REMAINING_RECT, ILI9341_BLACK, String(lastSeconds + 1) + " second" + ((lastSeconds + 1 == 1) ? "" : "s") + " remaining");
    }

    void update() override {
        if(Device::grindTimeRemaining <= 0) {
            Device::grindTimeRemaining = 0;
            Device::setRelay(false);
            Renderer::setScreen(ScreenType::COMPLETE);
            return;
        }
        delay(UPDATE_INTERVAL);
        Device::grindTimeRemaining -= UPDATE_INTERVAL;
        updateProgressBar();
        int newSeconds = (Device::grindTimeRemaining - 1) / 1000;
        if(newSeconds != lastSeconds) {
            lastSeconds = newSeconds;
            updateSecondsRemaining();
        }
        timeSinceLastGrindingUpdate -= UPDATE_INTERVAL;
        if(timeSinceLastGrindingUpdate <= 0) {
            timeSinceLastGrindingUpdate = 500;
            grindingIndicatorPhase++;
            grindingIndicatorPhase%=3;
            updateGrindingIndicator();
        }
    }

    void input(Device::Touch t) override {
        if(CANCEL_BUTTON_RECT.hasPoint(t)) {
            Device::grindTimeRemaining = 0;
            Device::setRelay(false);
            Renderer::setScreen(ScreenType::GRIND);
        }
    }
};