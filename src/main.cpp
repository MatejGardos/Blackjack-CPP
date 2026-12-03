#include "app.hpp"
#include "platform.hpp"

#include "raylib.h"

#include <memory>

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(960, 540, "Blackjack");

    SetExitKey(KEY_NULL);
    platform::configureWindow();

    int result = 0;

    {
        const auto app = std::make_unique<App>();

        if (app->loaded())
            platform::runMainLoop([](void* userData) { static_cast<App*>(userData)->frame(); }, app.get());
        else
            result = 1;
    }

    CloseWindow();

    return result;
}
