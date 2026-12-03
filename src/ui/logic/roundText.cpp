#include "ui/logic/roundText.hpp"

namespace {

ui::ResultTone toneFor(int net) {
    if (net > 0)
        return ui::ResultTone::Win;

    if (net < 0)
        return ui::ResultTone::Lose;

    return ui::ResultTone::Neutral;
}

std::string withNet(const std::string& label, int net) {
    return net == 0 ? label : label + " " + ui::formatNet(net);
}

const char* singleHandHeadline(core::HandOutcome outcome) {
    switch (outcome) {
        case core::HandOutcome::PlayerBlackjack: return "BLACKJACK";
        case core::HandOutcome::DealerBlackjack: return "DEALER BLACKJACK";
        case core::HandOutcome::PlayerWin:       return "YOU WIN";
        case core::HandOutcome::DealerWin:       return "DEALER WINS";
        case core::HandOutcome::PlayerBust:      return "BUST";
        case core::HandOutcome::DealerBust:      return "DEALER BUST";
        case core::HandOutcome::Push:            return "PUSH";
        case core::HandOutcome::Surrender:       return "SURRENDER";
    }

    return "";
}

const char* handLabel(core::HandOutcome outcome) {
    switch (outcome) {
        case core::HandOutcome::PlayerBlackjack:
        case core::HandOutcome::PlayerWin:
        case core::HandOutcome::DealerBust:      return "WIN";
        case core::HandOutcome::DealerBlackjack:
        case core::HandOutcome::DealerWin:       return "LOSE";
        case core::HandOutcome::PlayerBust:      return "BUST";
        case core::HandOutcome::Push:            return "PUSH";
        case core::HandOutcome::Surrender:       return "SURRENDER";
    }

    return "";
}

}  // namespace


namespace ui {

std::string formatNet(int net) {
    return net > 0 ? "+" + std::to_string(net) : std::to_string(net);
}

ResultText roundResult(const std::vector<core::PlayerHand>& hands, int roundNet, bool insurancePaid) {
    if (hands.empty())
        return {};

    ResultText result;
    if (hands.size() == 1) {
        if (!hands.front().outcome)
            return {};

        result = { withNet(singleHandHeadline(*hands.front().outcome), roundNet), toneFor(roundNet) };
    } else if (roundNet > 0) {
        result = { withNet("YOU WIN", roundNet), ResultTone::Win };
    } else if (roundNet < 0) {
        result = { withNet("YOU LOSE", roundNet), ResultTone::Lose };
    } else {
        result = { "EVEN", ResultTone::Neutral };
    }

    if (insurancePaid)
        result.text += " (INSURED)";

    return result;
}

ResultText handResult(const core::PlayerHand& hand) {
    if (!hand.outcome)
        return {};

    return { withNet(handLabel(*hand.outcome), hand.net()), toneFor(hand.net()) };
}

}  // namespace ui
