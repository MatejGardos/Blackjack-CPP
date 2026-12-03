#pragma once

#include "ui/widgets/theme.hpp"

#include "raylib.h"

#include <string>

namespace ui {

class Button {
public:
    Button(Rectangle bounds, const std::string& text, Color baseColor = theme::Button);

    bool update(Vector2 mousePosition);

    void draw() const;

    Rectangle bounds() const noexcept { return bounds_; }

    void setText(const std::string& text);
    void setHint(const std::string& hint);
    void setEnabled(bool enabled) noexcept;
    void setFocused(bool focused) noexcept;

    bool isEnabled() const noexcept { return enabled_; }
    bool isHovered() const noexcept { return hovered_; }

private:
    Rectangle bounds_;
    std::string text_;
    std::string hint_;
    Color baseColor_;

    bool enabled_ = true;
    bool hovered_ = false;
    bool pressed_ = false;
    bool focused_ = false;
};

}  // namespace ui
