#pragma once

#include "raylib.h"

#include <cstdint>

namespace graphics {

enum class ChipColor : std::uint8_t {
    Red,
    Blue,
    White,
    Purple,
    Green,
    Pink,
    Black,
    Orange
};

enum class ChipStack : std::uint8_t {
    One,
    Two,
    Three,
    Four
};

class ChipRenderer {
public:
    ChipRenderer() = default;
    ~ChipRenderer() { unload(); }

    ChipRenderer(const ChipRenderer&) = delete;
    ChipRenderer& operator=(const ChipRenderer&) = delete;

    bool load(const char* filePath);
    void unload() noexcept;

    void draw(ChipColor color, ChipStack stack, float x, float y, float scale = 1.0f) const noexcept;

    void drawCentered(ChipColor color, ChipStack stack, float centerX, float centerY, float scale = 1.0f) const noexcept;

private:
    Texture2D texture_{};
    bool loaded_ = false;

    static constexpr int CELL_WIDTH = 48;
    static constexpr int CELL_HEIGHT = 48;

    static constexpr int CHIP_WIDTH = 32;
};

}  // namespace graphics
