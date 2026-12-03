#include "ui/screens/keybindingsMenu.hpp"

#include "ui/logic/focus.hpp"
#include "ui/logic/layout.hpp"
#include "ui/widgets/input.hpp"
#include "ui/widgets/text.hpp"
#include "ui/widgets/theme.hpp"

#include <string>

namespace ui {

namespace {

constexpr int ROWS_PER_COLUMN = 7;
constexpr float ROW_TOP = 44.0f;
constexpr float ROW_HEIGHT = 18.0f;
constexpr float KEY_BUTTON_WIDTH = 62.0f;
constexpr float KEY_BUTTON_HEIGHT = 14.0f;

constexpr float LEFT_LABEL_X = 22.0f;
constexpr float RIGHT_LABEL_X = 252.0f;
constexpr float KEY_OFFSET = 150.0f;

constexpr int RESET_ID = 100;
constexpr int BACK_ID = 101;

constexpr int TITLE_Y = 12;
constexpr int HELP_Y = 196;
constexpr int HINT_Y = 214;

constexpr Rectangle RESET_BOUNDS = { CANVAS_CENTER_X - 112.0f, 244.0f, 108.0f, 18.0f };
constexpr Rectangle BACK_BOUNDS  = { CANVAS_CENTER_X + 4.0f,   244.0f, 108.0f, 18.0f };

constexpr bool isRightColumn(std::size_t row) {
    return row >= static_cast<std::size_t>(ROWS_PER_COLUMN);
}

float labelX(std::size_t row) {
    return isRightColumn(row) ? RIGHT_LABEL_X : LEFT_LABEL_X;
}

Rectangle keyButtonBounds(std::size_t row) {
    const std::size_t line = isRightColumn(row) ? row - ROWS_PER_COLUMN : row;

    return Rectangle{
        labelX(row) + KEY_OFFSET,
        ROW_TOP + static_cast<float>(line) * ROW_HEIGHT,
        KEY_BUTTON_WIDTH,
        KEY_BUTTON_HEIGHT
    };
}

}  // namespace

KeybindingsMenu::KeybindingsMenu()
    : reset_(RESET_BOUNDS, "RESET KEYS", Color{ 100, 75, 55, 255 }),
      back_(BACK_BOUNDS, "BACK", Color{ 65, 110, 75, 255 }) {
    for (Action action : AllActions) {
        const std::size_t row = rows_.size();

        rows_.push_back({ action, Button(keyButtonBounds(row), "") });
        focusOrder_.push_back(static_cast<int>(row));
    }

    focusOrder_.push_back(RESET_ID);
    focusOrder_.push_back(BACK_ID);
}

void KeybindingsMenu::open() {
    open_ = true;
    rebinding_.reset();
    reservedKeyPressed_ = false;
    keyboardFocus_ = false;
    focused_ = 0;

    input::discardQueuedKeys();
}

void KeybindingsMenu::startRebinding(Action action) {
    rebinding_ = action;
    reservedKeyPressed_ = false;

    input::discardQueuedKeys();
}

bool KeybindingsMenu::updateRebinding(Keybindings& bindings) {
    bool changed = false;

    for (int key = GetKeyPressed(); key != 0 && rebinding_; key = GetKeyPressed()) {
        if (key == KEY_ESCAPE) {
            rebinding_.reset();
        } else if (Keybindings::isReserved(key)) {
            reservedKeyPressed_ = true;
        } else if (bindings.rebind(*rebinding_, key)) {
            rebinding_.reset();
            changed = true;
        }
    }

    input::discardQueuedKeys();

    return changed;
}

bool KeybindingsMenu::activate(int id, Keybindings& bindings) {
    if (id == BACK_ID) {
        open_ = false;
        return false;
    }

    if (id == RESET_ID) {
        bindings.resetToDefaults();
        return true;
    }

    if (id >= 0 && id < static_cast<int>(rows_.size()))
        startRebinding(rows_[static_cast<std::size_t>(id)].action);

    return false;
}

void KeybindingsMenu::updateKeyboardFocus() {
    if (input::mouseUsed())
        keyboardFocus_ = false;

    const int direction = input::focusDirection();

    if (direction != 0) {
        if (keyboardFocus_)
            focused_ = stepFocus(focusOrder_, focused_, direction);

        keyboardFocus_ = true;
    }

    for (std::size_t i = 0; i < rows_.size(); i++)
        rows_[i].button.setFocused(keyboardFocus_ && focused_ == static_cast<int>(i));

    reset_.setFocused(keyboardFocus_ && focused_ == RESET_ID);
    back_.setFocused(keyboardFocus_ && focused_ == BACK_ID);
}

bool KeybindingsMenu::update(Keybindings& bindings, Vector2 mousePosition) {
    if (!open_)
        return false;

    for (Row& row : rows_) {
        const bool waiting = rebinding_ && *rebinding_ == row.action;

        row.button.setText(waiting ? "PRESS" : keyName(bindings.key(row.action)));
    }

    if (rebinding_)
        return updateRebinding(bindings);

    if (IsKeyPressed(KEY_ESCAPE)) {
        open_ = false;
        return false;
    }

    updateKeyboardFocus();

    if (input::confirmPressed())
        return activate(focused_, bindings);

    for (std::size_t i = 0; i < rows_.size(); i++) {
        if (rows_[i].button.update(mousePosition))
            return activate(static_cast<int>(i), bindings);
    }

    if (reset_.update(mousePosition))
        return activate(RESET_ID, bindings);

    if (back_.update(mousePosition))
        return activate(BACK_ID, bindings);

    return false;
}

void KeybindingsMenu::draw() const {
    DrawRectangle(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, theme::Panel);

    const int centerX = static_cast<int>(CANVAS_CENTER_X);

    drawTextCentered("CONTROLS", centerX, TITLE_Y, TextSize::Large, theme::Gold);

    for (std::size_t i = 0; i < rows_.size(); i++) {
        const Rectangle bounds = keyButtonBounds(i);
        const int textY = static_cast<int>(bounds.y + (bounds.height - static_cast<float>(TextSize::Small)) / 2.0f);

        drawText(actionLabel(rows_[i].action), static_cast<int>(labelX(i)), textY, TextSize::Small, theme::Text);
        rows_[i].button.draw();
    }

    std::string help = "CLICK A KEY, THEN PRESS THE NEW ONE";
    Color helpColor = theme::TextDim;

    if (rebinding_) {
        help = std::string("PRESS A KEY FOR ") + actionLabel(*rebinding_) + "  (ESC CANCELS)";
        helpColor = theme::Gold;

        if (reservedKeyPressed_) {
            help = "TAB, ENTER AND ARROWS ARE RESERVED. TRY ANOTHER";
            helpColor = theme::Lose;
        }
    }

    drawTextCentered(help, centerX, HELP_Y, TextSize::Small, helpColor);
    drawTextCentered("TAB / ARROWS: MOVE    ENTER: SELECT    ESC: BACK", centerX, HINT_Y, TextSize::Small, theme::TextDim);

    reset_.draw();
    back_.draw();
}

}  // namespace ui
