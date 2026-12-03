#pragma once

#include <array>
#include <cstddef>

namespace ui {

enum class Action {
    Hit,
    Stand,
    DoubleDown,
    Split,
    Surrender,

    TakeInsurance,
    DeclineInsurance,

    Chip10,
    Chip20,
    Chip50,
    ClearBet,
    Deal,

    Rebuy
};

inline constexpr std::size_t ACTION_COUNT = 13;

inline constexpr std::array<Action, ACTION_COUNT> AllActions = {
    Action::Hit, Action::Stand, Action::DoubleDown, Action::Split, Action::Surrender,
    Action::TakeInsurance, Action::DeclineInsurance,
    Action::Chip10, Action::Chip20, Action::Chip50, Action::ClearBet, Action::Deal,
    Action::Rebuy
};

inline constexpr std::size_t index(Action action) {
    return static_cast<std::size_t>(action);
}

const char* actionLabel(Action action);

const char* actionId(Action action);

int chipValue(Action action);

}  // namespace ui
