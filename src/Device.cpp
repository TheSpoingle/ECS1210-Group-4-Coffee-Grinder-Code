#include "Device.h"

namespace Device {
    // Device interface definitions
    Adafruit_ILI9341 display(TFT_CS, TFT_DC, TFT_RST);
    XPT2046_Touchscreen touch(TOUCH_CS, TOUCH_IRQ);

    int grindTimeRemaining = 0;

    // Start all components
    void setupDevice() {
        Serial.begin(115200);

        pinMode(RELAY_PIN, OUTPUT);
        setRelay(false);

        pinMode(TFT_CS, OUTPUT);
        pinMode(TOUCH_CS, OUTPUT);

        digitalWrite(TFT_CS, HIGH);
        digitalWrite(TOUCH_CS, HIGH);

        SPI.begin();

        display.begin();
        display.setRotation(1);

        touch.begin();
        touch.setRotation(1);

        display.setFont(&FreeSerif12pt7b);
    }

    // Toggle relay helper
    // Used in the grinding screen
    void setRelay(bool active) {
        if(active) {
            digitalWrite(RELAY_PIN, HIGH);
        } else {
            digitalWrite(RELAY_PIN, LOW);
        }
    }

    void clearScreen() {
        display.fillScreen(ILI9341_BLACK);
    }

    // Get touch as a Touch() object for use in UI screens
    Touch* getTouch() {
        if (!touch.touched()) {
            return nullptr;
        }

        digitalWrite(TFT_CS, HIGH); // Deselect TFT while reading touch

        TS_Point p = touch.getPoint();

        // Convert raw touch coordinatess
        int16_t x = map(p.x, 3900 + 200, 200 + 200, 0, display.width() - 1);
        int16_t y = map(p.y, 3800, 200, 0, display.height() - 1);

        x = constrain(x, 0, display.width() - 1);
        y = constrain(y, 0, display.height() - 1);

        return new Touch(x, y, p.z);
    }
}