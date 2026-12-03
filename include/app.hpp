#pragma once

#include "core/game.hpp"
#include "graphics/cardRenderer.hpp"
#include "graphics/chipRenderer.hpp"
#include "ui/logic/dealPacer.hpp"
#include "ui/logic/keybindings.hpp"
#include "ui/screens/actionBar.hpp"
#include "ui/screens/gameView.hpp"
#include "ui/screens/keybindingsMenu.hpp"
#include "ui/widgets/canvas.hpp"

class App {
public:
    App();

    bool loaded() const noexcept { return loaded_; }

    void frame();

private:
    ui::Canvas canvas_;

    graphics::CardRenderer cardRenderer_;
    graphics::ChipRenderer chipRenderer_;
    bool loaded_ = false;

    core::Game game_;
    ui::DealPacer pacer_;
    ui::Keybindings keys_;

    ui::GameView view_;
    ui::ActionBar actionBar_;
    ui::KeybindingsMenu menu_;
};
