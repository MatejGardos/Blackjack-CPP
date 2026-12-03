#include "graphics/cardRenderer.hpp"

#include <algorithm>

namespace graphics {

bool CardRenderer::load(const char* filePath) {
    unload();

    texture_ = LoadTexture(filePath);
    loaded_ = IsTextureValid(texture_);

    if (loaded_)
        SetTextureFilter(texture_, TEXTURE_FILTER_POINT);

    return loaded_;
}

void CardRenderer::unload() {
    if (!loaded_)
        return;

    UnloadTexture(texture_);
    texture_ = {};
    loaded_ = false;
}

int CardRenderer::suitRow(core::Suit suit) {
    switch (suit) {
        case core::Suit::Hearts:   return 0;
        case core::Suit::Diamonds: return 1;
        case core::Suit::Spades:   return 2;
        case core::Suit::Clubs:    return 3;
    }

    return 0;
}

void CardRenderer::draw(const core::Card& card, float x, float y, float scale) const {
    drawCell(static_cast<int>(card.rank) - 1, suitRow(card.suit), x, y, scale);
}

void CardRenderer::drawBack(float x, float y, float scale, int variant) const {
    drawCell(std::clamp(variant, 0, BACK_VARIANTS - 1), BACK_ROW, x, y, scale);
}

void CardRenderer::drawCell(int column, int row, float x, float y, float scale) const {
    if (!loaded_)
        return;

    const Rectangle source = {
        static_cast<float>(column * CARD_WIDTH),
        static_cast<float>(row * CARD_HEIGHT),
        static_cast<float>(CARD_WIDTH),
        static_cast<float>(CARD_HEIGHT)
    };

    const Rectangle destination = {
        x,
        y,
        CARD_WIDTH * scale,
        CARD_HEIGHT * scale
    };

    DrawTexturePro(texture_, source, destination, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
}

}  // namespace graphics
