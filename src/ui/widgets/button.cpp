#include "ui/widgets/button.hpp"

#include "ui/widgets/text.hpp"

#include <algorithm>

namespace ui {

namespace {

Color adjustColor(Color color, int amount) {
    auto adjust = [amount](unsigned char channel) {
        return static_cast<unsigned char>(std::clamp(static_cast<int>(channel) + amount, 0, 255));
    };

    return Color{ adjust(color.r), adjust(color.g), adjust(color.b), color.a };
}

}  // namespace

Button::Button(Rectangle bounds, const std::string& text, Color baseColor)
    : bounds_(bounds),
      text_(text),
      baseColor_(baseColor) {}

bool Button::update(Vector2 mousePosition) {
    hovered_ = enabled_ && CheckCollisionPointRec(mousePosition, bounds_);

    if (!enabled_) {
        pressed_ = false;
        return false;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        pressed_ = hovered_;

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        const bool clicked = pressed_ && hovered_;
        pressed_ = false;

        return clicked;
    }

    return false;
}

void Button::draw() const {
    const bool held = pressed_ && hovered_;

    Color fill = baseColor_;
    if (!enabled_)
        fill = theme::ButtonDisabled;
    else if (held)
        fill = adjustColor(baseColor_, -25);
    else if (hovered_)
        fill = adjustColor(baseColor_, 30);

    Rectangle visual = bounds_;
    if (held)
        visual.y += 1.0f;

    DrawRectangleRec(visual, fill);
    DrawRectangleLinesEx(bounds_, 1.0f, theme::Border);

    if (focused_ && enabled_) {
        const Rectangle inner = { bounds_.x + 1.0f, bounds_.y + 1.0f, bounds_.width - 2.0f, bounds_.height - 2.0f };

        DrawRectangleLinesEx(bounds_, 1.0f, theme::Gold);
        DrawRectangleLinesEx(inner, 1.0f, theme::Gold);
    }

    constexpr TextSize size = TextSize::Small;
    const int textY = static_cast<int>(visual.y + (visual.height - static_cast<float>(size)) / 2.0f);

    drawTextCentered(
        text_,
        static_cast<int>(bounds_.x + bounds_.width / 2.0f),
        textY,
        size,
        enabled_ ? theme::Text : theme::TextDisabled
    );

    if (!hint_.empty()) {
        drawTextRight(
            hint_,
            static_cast<int>(bounds_.x + bounds_.width) - 4,
            textY,
            size,
            enabled_ ? theme::TextDim : theme::TextDisabled
        );
    }
}

void Button::setText(const std::string& text) {
    text_ = text;
}

void Button::setHint(const std::string& hint) {
    hint_ = hint;
}

void Button::setEnabled(bool enabled) noexcept {
    enabled_ = enabled;

    if (!enabled_) {
        hovered_ = false;
        pressed_ = false;
    }
}

void Button::setFocused(bool focused) noexcept {
    focused_ = focused;
}

}  // namespace ui
