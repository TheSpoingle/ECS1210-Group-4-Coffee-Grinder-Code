#include "UI.h"

// Show button with text in the center
void UI::drawButton(const Rect &rect, uint16_t color, String text) {
    Device::display.fillRoundRect(rect.x, rect.y, rect.w, rect.h, 12, color);
    displayCenteredText(rect, text);
}

// Evenly fit text inside of a rect centered both horizontally and vertically
void UI::displayCenteredText(const Rect &rect, String text) {
    const int16_t lineHeight = 20;
    const uint8_t maxLines = 10;

    String lines[maxLines];
    uint8_t lineCount = 0;

    // Split text into lines
    int start = 0;

    while (start <= text.length() && lineCount < maxLines) {
        int end = text.indexOf('\n', start);

        if (end == -1) {
            end = text.length();
        }

        lines[lineCount++] = text.substring(start, end);

        start = end + 1;
    }

    // Calculate total text height
    int16_t totalHeight = lineCount * lineHeight;

    // Center the text block vertically
    int16_t startY = rect.y + (rect.h - totalHeight) / 2;

    // Draw each line centered horizontally
    for (uint8_t i = 0; i < lineCount; i++) {
        int16_t x1, y1;
        uint16_t textWidth, textHeight;

        Device::display.getTextBounds(
            lines[i], 0, 0,
            &x1, &y1,
            &textWidth, &textHeight
        );

        int16_t x = rect.x + (rect.w - textWidth) / 2 - x1;
        int16_t y = startY + i * lineHeight - y1;

        Device::display.setCursor(x, y);
        Device::display.print(lines[i]);
    }
}
