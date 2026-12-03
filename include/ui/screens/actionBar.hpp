#pragma once

#include "core/game.hpp"
#include "graphics/chipRenderer.hpp"
#include "ui/logic/action.hpp"
#include "ui/logic/focus.hpp"
#include "ui/logic/keybindings.hpp"
#include "ui/widgets/button.hpp"

#include <array>
#include <optional>

namespace ui {

class ActionBar {
public:
    explicit ActionBar(const graphics::ChipRenderer& chips);

    bool update(core::Game& game, Vector2 mousePosition, bool locked, const Keybindings& keys);

    void draw() const;

private:
    struct Entry {
        Action action;
        Button button;
        std::optional<graphics::ChipColor> chip;
        bool visible = false;
    };

    const graphics::ChipRenderer& chips_;

    std::array<Entry, ACTION_COUNT> entries_;
    Button menuButton_;

    int focused_ = -1;
    bool keyboardFocus_ = false;

    Entry& entry(Action action);
    const Entry& entry(Action action) const;

    static bool isUsable(const Entry& entry);

    void refresh(const core::Game& game, bool locked, const Keybindings& keys);
    void updateFocus(const core::Game& game);
    void perform(Action action, core::Game& game) const;
};

}  // namespace ui
