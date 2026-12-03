#pragma once

#include "ui/logic/action.hpp"
#include "ui/logic/keybindings.hpp"
#include "ui/widgets/button.hpp"

#include "raylib.h"

#include <optional>
#include <vector>

namespace ui {

class KeybindingsMenu {
public:
    KeybindingsMenu();

    void open();
    bool isOpen() const noexcept { return open_; }

    bool update(Keybindings& bindings, Vector2 mousePosition);

    void draw() const;

private:
    struct Row {
        Action action;
        Button button;
    };

    std::vector<Row> rows_;
    std::vector<int> focusOrder_;
    Button reset_;
    Button back_;

    bool open_ = false;
    std::optional<Action> rebinding_;
    bool reservedKeyPressed_ = false;

    int focused_ = 0;
    bool keyboardFocus_ = false;

    bool updateRebinding(Keybindings& bindings);
    void updateKeyboardFocus();
    bool activate(int id, Keybindings& bindings);
    void startRebinding(Action action);
};

}  // namespace ui
