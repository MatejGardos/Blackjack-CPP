#include "ui/logic/action.hpp"

namespace ui {

const char* actionLabel(Action action) {
    switch (action) {
        case Action::Hit:              return "HIT";
        case Action::Stand:            return "STAND";
        case Action::DoubleDown:       return "DOUBLE DOWN";
        case Action::Split:            return "SPLIT";
        case Action::Surrender:        return "SURRENDER";
        case Action::TakeInsurance:    return "TAKE INSURANCE";
        case Action::DeclineInsurance: return "NO INSURANCE";
        case Action::Chip10:           return "BET +10";
        case Action::Chip20:           return "BET +20";
        case Action::Chip50:           return "BET +50";
        case Action::ClearBet:         return "CLEAR BET";
        case Action::Deal:             return "DEAL";
        case Action::Rebuy:            return "REBUY";
    }

    return "";
}

const char* actionId(Action action) {
    switch (action) {
        case Action::Hit:              return "hit";
        case Action::Stand:            return "stand";
        case Action::DoubleDown:       return "double";
        case Action::Split:            return "split";
        case Action::Surrender:        return "surrender";
        case Action::TakeInsurance:    return "insure";
        case Action::DeclineInsurance: return "decline";
        case Action::Chip10:           return "chip10";
        case Action::Chip20:           return "chip20";
        case Action::Chip50:           return "chip50";
        case Action::ClearBet:         return "clear";
        case Action::Deal:             return "deal";
        case Action::Rebuy:            return "rebuy";
    }

    return "";
}

int chipValue(Action action) {
    switch (action) {
        case Action::Chip10: return 10;
        case Action::Chip20: return 20;
        case Action::Chip50: return 50;
        default:             return 0;
    }
}

}  // namespace ui
