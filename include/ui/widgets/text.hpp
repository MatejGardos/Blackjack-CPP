#pragma once

#include "raylib.h"

#include <string>

namespace ui {

enum class TextSize : int {
    Small = 10,
    Large = 20
};

int textWidth(const std::string& text, TextSize size);

void drawText(const std::string& text, int x, int y, TextSize size, Color color);
void drawTextCentered(const std::string& text, int centerX, int y, TextSize size, Color color);
void drawTextRight(const std::string& text, int rightX, int y, TextSize size, Color color);

}  // namespace ui
