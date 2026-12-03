#include "ui/widgets/canvas.hpp"

#include <algorithm>

namespace ui {

Canvas::Canvas(int width, int height, Color background)
    : target_(LoadRenderTexture(width, height)),
      width_(width),
      height_(height),
      background_(background) {
    SetTextureFilter(target_.texture, TEXTURE_FILTER_POINT);
}

Canvas::~Canvas() {
    UnloadRenderTexture(target_);
}

void Canvas::begin() const {
    BeginTextureMode(target_);
    ClearBackground(background_);
}

void Canvas::end() const {
    EndTextureMode();
}

float Canvas::scale() const {
    return std::min(
        static_cast<float>(GetScreenWidth()) / static_cast<float>(width_),
        static_cast<float>(GetScreenHeight()) / static_cast<float>(height_)
    );
}

Rectangle Canvas::destination() const {
    const float scaledWidth = static_cast<float>(width_) * scale();
    const float scaledHeight = static_cast<float>(height_) * scale();

    return Rectangle{
        (static_cast<float>(GetScreenWidth()) - scaledWidth) / 2.0f,
        (static_cast<float>(GetScreenHeight()) - scaledHeight) / 2.0f,
        scaledWidth,
        scaledHeight
    };
}

Vector2 Canvas::mousePosition() const {
    const Rectangle dest = destination();
    const Vector2 mouse = GetMousePosition();

    return Vector2{
        (mouse.x - dest.x) / scale(),
        (mouse.y - dest.y) / scale()
    };
}

void Canvas::present() const {
    BeginDrawing();
    ClearBackground(BLACK);

    const Rectangle source = {
        0.0f,
        0.0f,
        static_cast<float>(width_),
        -static_cast<float>(height_)
    };

    DrawTexturePro(target_.texture, source, destination(), Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);

    EndDrawing();
}

}  // namespace ui
