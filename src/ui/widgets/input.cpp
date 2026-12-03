#include "ui/widgets/input.hpp"

#include "ui/logic/keyCodes.hpp"

#include "raylib.h"

static_assert(ui::keycode::SPACE == KEY_SPACE);
static_assert(ui::keycode::ESCAPE == KEY_ESCAPE);
static_assert(ui::keycode::ENTER == KEY_ENTER);
static_assert(ui::keycode::TAB == KEY_TAB);
static_assert(ui::keycode::RIGHT == KEY_RIGHT);
static_assert(ui::keycode::LEFT == KEY_LEFT);
static_assert(ui::keycode::DOWN == KEY_DOWN);
static_assert(ui::keycode::UP == KEY_UP);
static_assert(ui::keycode::F1 == KEY_F1);
static_assert(ui::keycode::F12 == KEY_F12);
static_assert(ui::keycode::KEYPAD0 == KEY_KP_0);
static_assert(ui::keycode::KEYPAD9 == KEY_KP_9);
static_assert(ui::keycode::KEYPAD_ENTER == KEY_KP_ENTER);
static_assert(ui::keycode::LEFT_SHIFT == KEY_LEFT_SHIFT);
static_assert(ui::keycode::LEFT_CONTROL == KEY_LEFT_CONTROL);
static_assert(ui::keycode::LEFT_ALT == KEY_LEFT_ALT);
static_assert(ui::keycode::RIGHT_SHIFT == KEY_RIGHT_SHIFT);
static_assert(ui::keycode::RIGHT_CONTROL == KEY_RIGHT_CONTROL);
static_assert(ui::keycode::RIGHT_ALT == KEY_RIGHT_ALT);
static_assert(ui::keycode::MAX == KEY_KB_MENU);

static_assert('H' == KEY_H);
static_assert('S' == KEY_S);
static_assert('D' == KEY_D);
static_assert('P' == KEY_P);
static_assert('R' == KEY_R);

static_assert('I' == KEY_I);
static_assert('N' == KEY_N);
static_assert('C' == KEY_C);
static_assert('B' == KEY_B);

static_assert('1' == KEY_ONE);
static_assert('2' == KEY_TWO);
static_assert('3' == KEY_THREE);

namespace ui::input {

int focusDirection() {
    if (IsKeyPressed(KEY_TAB)) {
        const bool shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
        return shift ? -1 : 1;
    }

    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_DOWN))
        return 1;

    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_UP))
        return -1;

    return 0;
}

bool confirmPressed() {
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
}

bool mouseUsed() {
    const Vector2 delta = GetMouseDelta();

    return delta.x != 0.0f || delta.y != 0.0f || IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void discardQueuedKeys() {
    while (GetKeyPressed() != 0) {}
}

}  // namespace ui::input
