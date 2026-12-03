#pragma once

#include "raylib.h"

#include "core/card.hpp"

namespace graphics {

class CardRenderer {
public:
    static constexpr int CARD_WIDTH = 48;
    static constexpr int CARD_HEIGHT = 64;

    CardRenderer() = default;
    ~CardRenderer() { unload(); }

    CardRenderer(const CardRenderer&) = delete;
    CardRenderer& operator=(const CardRenderer&) = delete;

    bool load(const char* filePath);
    void unload();

    void draw(const core::Card& card, float x, float y, float scale = 1.0f) const;
    void drawBack(float x, float y, float scale = 1.0f, int variant = 0) const;

private:
    Texture2D texture_{};
    bool loaded_ = false;

    static constexpr int BACK_ROW = 4;
    static constexpr int BACK_VARIANTS = 8;

    static int suitRow(core::Suit suit);

    void drawCell(int column, int row, float x, float y, float scale) const;
};

}  // namespace graphics
