#pragma once

#include "core/hand.hpp"

#include <cstddef>

namespace core {

enum class SurrenderType {
    None,
    Early,
    Late
};

enum class HandOutcome {
    PlayerBlackjack,
    DealerBlackjack,
    PlayerWin,
    DealerWin,
    PlayerBust,
    DealerBust,
    Push,
    Surrender
};

struct BlackjackConfig {
    bool dealerHitsSoft17 = false;

    bool allowDoubleDown = true;
    bool allowDoubleAfterSplit = true;

    bool allowSplit = true;
    bool allowResplitting = true;

    bool allowInsurance = true;

    int maxHands = 3;
    
    int reshuffleBelow = 15;

    SurrenderType surrender = SurrenderType::Late;

    double blackjackProfitMultiplier = 1.5;
    double insuranceProfitMultiplier = 2.0;

    double surrenderRefundFraction = 0.5;
};

struct HandState {
    bool fromSplit = false;
    bool hasActed = false;
    bool doubledDown = false;
};

class BlackjackRules {
public:
    explicit BlackjackRules(BlackjackConfig config = {});

    bool isNaturalBlackjack(const Hand& hand, const HandState& state) const noexcept;

    bool dealerShouldHit(const Hand& dealerHand) const noexcept;

    bool canHit(const Hand& hand, const HandState& state) const noexcept;
    bool canDoubleDown(const Hand& hand, const HandState& state) const noexcept;
    bool canSplit(const Hand& hand, const HandState& state, std::size_t handsInRound) const noexcept;
    bool canTakeInsurance(const Card& dealerUpCard, bool insuranceDecisionOpen, bool insuranceAlreadyTaken) const noexcept;
    bool canSurrender(const Hand& hand, const HandState& state, bool dealerPeekComplete, bool dealerHasBlackjack) const noexcept;

    HandOutcome compareHands(const Hand& playerHand, const Hand& dealerHand, const HandState& playerState) const noexcept;

    double blackjackProfitMultiplier() const noexcept;
    double insuranceProfitMultiplier() const noexcept;
    double surrenderRefundFraction() const noexcept;

    const BlackjackConfig& config() const noexcept;

private:
    BlackjackConfig config_;
};

}  // namespace core
