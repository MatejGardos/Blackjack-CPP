#pragma once

#include <algorithm>
#include <cstddef>

namespace ui {

inline constexpr int CANVAS_WIDTH = 480;
inline constexpr int CANVAS_HEIGHT = 270;
inline constexpr float CANVAS_CENTER_X = CANVAS_WIDTH / 2.0f;

struct RowLayout {
    float startX;
    float spacing;
};

inline RowLayout layoutCardRow(
    std::size_t count,
    float centerX,
    float availableWidth,
    float cardWidth,
    float preferredSpacing
) {
    if (count <= 1)
        return { centerX - cardWidth / 2.0f, preferredSpacing };

    const float fitSpacing = (availableWidth - cardWidth) / static_cast<float>(count - 1);
    const float spacing = std::max(0.0f, std::min(preferredSpacing, fitSpacing));
    const float totalWidth = cardWidth + static_cast<float>(count - 1) * spacing;

    return { centerX - totalWidth / 2.0f, spacing };
}

inline float slotCenterX(std::size_t index, std::size_t count, float totalWidth) {
    return totalWidth * (static_cast<float>(index) + 0.5f) / static_cast<float>(count);
}

}  // namespace ui
