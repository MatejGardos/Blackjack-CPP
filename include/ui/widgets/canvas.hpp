#pragma once

#include "raylib.h"

namespace ui {

class Canvas {
public:
    Canvas(int width, int height, Color background);
    ~Canvas();

    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;

    void begin() const;
    void end() const;

    void present() const;

    Vector2 mousePosition() const;

private:
    RenderTexture2D target_;
    int width_;
    int height_;
    Color background_;

    float scale() const;
    Rectangle destination() const;
};

}  // namespace ui
