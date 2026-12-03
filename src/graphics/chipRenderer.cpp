#include "graphics/chipRenderer.hpp"

#include <cstdint>

namespace graphics {

bool ChipRenderer::load(const char* filePath){
    if (loaded_)
        unload();

    texture_ = LoadTexture(filePath);
    loaded_ = IsTextureValid(texture_);

    if (loaded_)
        SetTextureFilter(texture_, TEXTURE_FILTER_POINT);

    return loaded_;
}

void ChipRenderer::unload() noexcept {
    if (loaded_) {
        UnloadTexture(texture_);
        texture_ = {};
        loaded_ = false;
    }
}

void ChipRenderer::draw(ChipColor color, ChipStack stack, float x, float y, float scale) const noexcept {
    if (!loaded_)
        return;

    const int colorIndex = static_cast<int>(color);
    const int stackIndex = static_cast<int>(stack);

    if (colorIndex < 0 || colorIndex > 7 || stackIndex < 0 || stackIndex > 3)
        return;

    const int row = colorIndex / 2;
    const int colorGroup = colorIndex % 2;

    const int column = colorGroup * 4 + stackIndex;

    const Rectangle source = {
        static_cast<float>(column * CELL_WIDTH),
        static_cast<float>(row * CELL_HEIGHT),
        static_cast<float>(CHIP_WIDTH),
        static_cast<float>(CELL_HEIGHT)
    };

    const Rectangle destination = {
        x,
        y,
        CHIP_WIDTH * scale,
        CELL_HEIGHT * scale
    };

    DrawTexturePro(
        texture_,
        source,
        destination,
        Vector2{ 0.0f, 0.0f },
        0.0f,
        WHITE
    );
}

void ChipRenderer::drawCentered(ChipColor color, ChipStack stack, float centerX, float centerY, float scale) const noexcept {
    constexpr float stackTop[] = { 18.0f, 16.0f, 12.0f, 4.0f };

    const int stackIndex = static_cast<int>(stack);
    if (stackIndex < 0 || stackIndex > 3)
        return;

    const float bodyCenter = (stackTop[stackIndex] + CELL_HEIGHT) / 2.0f;

    draw(
        color,
        stack,
        centerX - CHIP_WIDTH * scale / 2.0f,
        centerY - bodyCenter * scale,
        scale
    );
}

}  // namespace graphics
