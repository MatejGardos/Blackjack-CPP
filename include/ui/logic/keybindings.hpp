#pragma once

#include "ui/logic/action.hpp"

#include <array>
#include <optional>
#include <string>

namespace ui {

class Keybindings {
public:
    Keybindings();

    int key(Action action) const noexcept;
    std::optional<Action> actionFor(int key) const noexcept;

    bool rebind(Action action, int key);

    void resetToDefaults();

    static bool isReserved(int key) noexcept;

    std::string serialize() const;
    void deserialize(const std::string& text);

private:
    std::array<int, ACTION_COUNT> keys_;
};

std::string keyName(int key);

std::string shortKeyName(int key);

}  // namespace ui
