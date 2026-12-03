#pragma once

#include "core/game.hpp"

#include <string>
#include <vector>

namespace ui {

enum class ResultTone {
    Win,
    Lose,
    Neutral
};

struct ResultText {
    std::string text;
    ResultTone tone = ResultTone::Neutral;
};

std::string formatNet(int net);

ResultText roundResult(const std::vector<core::PlayerHand>& hands, int roundNet, bool insurancePaid = false);

ResultText handResult(const core::PlayerHand& hand);

}  // namespace ui
