#include "app.hpp"

#include "platform.hpp"
#include "ui/logic/layout.hpp"
#include "ui/widgets/theme.hpp"

#include "raylib.h"

namespace {

constexpr float SECONDS_PER_DEAL_STEP = 0.4f;

}  // namespace

App::App()
    : canvas_(ui::CANVAS_WIDTH, ui::CANVAS_HEIGHT, ui::theme::Table),
      pacer_(SECONDS_PER_DEAL_STEP),
      view_(cardRenderer_, pacer_),
      actionBar_(chipRenderer_) {
    if (!cardRenderer_.load(platform::findAsset("cards.png").c_str())) {
        TraceLog(LOG_ERROR, "Failed to load card sprites!");
        return;
    }

    if (!chipRenderer_.load(platform::findAsset("chips.png").c_str())) {
        TraceLog(LOG_ERROR, "Failed to load chip sprites!");
        return;
    }

    keys_.deserialize(platform::loadSettings());
    loaded_ = true;
}

void App::frame() {
    pacer_.update(GetFrameTime(), game_);

    if (menu_.isOpen()) {
        if (menu_.update(keys_, canvas_.mousePosition()))
            platform::saveSettings(keys_.serialize());
    } else {
        const bool wantsMenu = actionBar_.update(game_, canvas_.mousePosition(), pacer_.isBusy(game_), keys_);

        if (wantsMenu || IsKeyPressed(KEY_ESCAPE))
            menu_.open();
    }

    canvas_.begin();

    if (menu_.isOpen()) {
        menu_.draw();
    } else {
        view_.draw(game_);
        actionBar_.draw();
    }

    canvas_.end();
    canvas_.present();
}
