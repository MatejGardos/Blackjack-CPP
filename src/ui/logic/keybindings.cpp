#include "ui/logic/keybindings.hpp"

#include "ui/logic/keyCodes.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>

namespace ui {

namespace {

constexpr std::array<int, ACTION_COUNT> DEFAULT_KEYS = {
    'H',             // Hit
    'S',             // Stand
    'D',             // DoubleDown
    'P',             // Split
    'R',             // Surrender
    'I',             // TakeInsurance
    'N',             // DeclineInsurance
    '1',             // Chip10
    '2',             // Chip20
    '3',             // Chip50
    'C',             // ClearBet
    keycode::SPACE,  // Deal
    'B'              // Rebuy
};

}  // namespace

Keybindings::Keybindings() : keys_(DEFAULT_KEYS) {}

int Keybindings::key(Action action) const noexcept {
    return keys_[index(action)];
}

std::optional<Action> Keybindings::actionFor(int key) const noexcept {
    for (Action action : AllActions) {
        if (keys_[index(action)] == key)
            return action;
    }

    return std::nullopt;
}

bool Keybindings::isReserved(int key) noexcept {
    return key == keycode::TAB
        || key == keycode::ENTER
        || key == keycode::KEYPAD_ENTER
        || key == keycode::ESCAPE
        || key == keycode::LEFT
        || key == keycode::RIGHT
        || key == keycode::UP
        || key == keycode::DOWN;
}

bool Keybindings::rebind(Action action, int key) {
    if (key <= 0 || key > keycode::MAX || isReserved(key))
        return false;

    const int previous = keys_[index(action)];

    if (const auto owner = actionFor(key); owner && *owner != action)
        keys_[index(*owner)] = previous;

    keys_[index(action)] = key;

    return true;
}

void Keybindings::resetToDefaults() {
    keys_ = DEFAULT_KEYS;
}

std::string Keybindings::serialize() const {
    std::string text;

    for (Action action : AllActions)
        text += std::string(actionId(action)) + "=" + std::to_string(keys_[index(action)]) + "\n";

    return text;
}

void Keybindings::deserialize(const std::string& text) {
    std::size_t start = 0;

    while (start <= text.size()) {
        std::size_t end = text.find_first_of("\n;", start);
        if (end == std::string::npos)
            end = text.size();

        const std::string line = text.substr(start, end - start);
        start = end + 1;

        const std::size_t equals = line.find('=');
        if (equals == std::string::npos)
            continue;

        std::string name = line.substr(0, equals);
        name.erase(std::remove_if(name.begin(), name.end(), [](unsigned char c) { return std::isspace(c); }), name.end());

        const std::string value = line.substr(equals + 1);
        char* parsedEnd = nullptr;
        const long code = std::strtol(value.c_str(), &parsedEnd, 10);

        if (parsedEnd == value.c_str())
            continue;

        for (Action action : AllActions) {
            if (name == actionId(action)) {
                rebind(action, static_cast<int>(code));
                break;
            }
        }
    }
}

std::string keyName(int key) {
    if ((key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9'))
        return std::string(1, static_cast<char>(key));

    if (key >= keycode::F1 && key <= keycode::F12)
        return "F" + std::to_string(key - keycode::F1 + 1);

    if (key >= keycode::KEYPAD0 && key <= keycode::KEYPAD9)
        return "NUM " + std::to_string(key - keycode::KEYPAD0);

    switch (key) {
        case keycode::SPACE:        return "SPACE";
        case keycode::ESCAPE:       return "ESC";
        case keycode::ENTER:        return "ENTER";
        case keycode::TAB:          return "TAB";
        case keycode::LEFT:         return "LEFT";
        case keycode::RIGHT:        return "RIGHT";
        case keycode::UP:           return "UP";
        case keycode::DOWN:         return "DOWN";
        case keycode::LEFT_SHIFT:
        case keycode::RIGHT_SHIFT:   return "SHIFT";
        case keycode::LEFT_CONTROL:
        case keycode::RIGHT_CONTROL: return "CTRL";
        case keycode::LEFT_ALT:
        case keycode::RIGHT_ALT:     return "ALT";
        case '\'':
        case ',':
        case '-':
        case '.':
        case '/':
        case ';':
        case '=':
        case '[':
        case '\\':
        case ']':
        case '`':                    return std::string(1, static_cast<char>(key));
        default:                     break;
    }

    return "KEY " + std::to_string(key);
}

std::string shortKeyName(int key) {
    if (key == keycode::SPACE)
        return "SPC";

    std::string name = keyName(key);

    return name.size() <= 3 ? name : name.substr(0, 3);
}

}  // namespace ui
