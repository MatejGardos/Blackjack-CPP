#include "ui/widgets/text.hpp"

#include "ui/widgets/theme.hpp"

namespace ui {

int textWidth(const std::string& text, TextSize size) {
    return MeasureText(text.c_str(), static_cast<int>(size));
}

void drawText(const std::string& text, int x, int y, TextSize size, Color color) {
    const int fontSize = static_cast<int>(size);
    const int shadowOffset = fontSize / 10;

    DrawText(text.c_str(), x + shadowOffset, y + shadowOffset, fontSize, theme::Shadow);
    DrawText(text.c_str(), x, y, fontSize, color);
}

void drawTextCentered(const std::string& text, int centerX, int y, TextSize size, Color color) {
    drawText(text, centerX - textWidth(text, size) / 2, y, size, color);
}

void drawTextRight(const std::string& text, int rightX, int y, TextSize size, Color color) {
    drawText(text, rightX - textWidth(text, size), y, size, color);
}

}  // namespace ui
