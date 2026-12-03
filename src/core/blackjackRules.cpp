#include "core/blackjackRules.hpp"

namespace core {

BlackjackRules::BlackjackRules(BlackjackConfig config) : config_(config) {}

bool BlackjackRules::isNaturalBlackjack(const Hand& hand, const HandState& state) const noexcept {
    return !state.fromSplit && hand.isBlackjack();
}

bool BlackjackRules::dealerShouldHit(const Hand& dealerHand) const noexcept {
    const int total = dealerHand.value();

    if (total < 17)
        return true;

    if (total > 17)
        return false;

    return config_.dealerHitsSoft17 && dealerHand.isSoft();
}

bool BlackjackRules::canHit(const Hand& hand, const HandState& state) const noexcept {
    if (hand.isBust() || hand.value() >= 21)
        return false;

    if (state.doubledDown)
        return false;

    return true;
}

bool BlackjackRules::canDoubleDown(const Hand& hand, const HandState& state) const noexcept {
    if (!config_.allowDoubleDown)
        return false;

    if (state.hasActed || state.doubledDown)
        return false;

    if (hand.size() != 2)
        return false;

    if (hand.value() == 21)
        return false;

    if (state.fromSplit && !config_.allowDoubleAfterSplit)
        return false;

    return true;
}

bool BlackjackRules::canSplit(const Hand& hand, const HandState& state, std::size_t handsInRound) const noexcept {
    if (!config_.allowSplit)
        return false;

    if (state.hasActed || hand.size() != 2)
        return false;

    if (handsInRound >= static_cast<std::size_t>(config_.maxHands))
        return false;

    if (state.fromSplit && !config_.allowResplitting)
        return false;

    const auto& cards = hand.cards();

    return cards[0].blackjackValue() == cards[1].blackjackValue();
}

bool BlackjackRules::canTakeInsurance(
    const Card& dealerUpCard,
    bool insuranceDecisionOpen,
    bool insuranceAlreadyTaken
) const noexcept {
    if (!config_.allowInsurance)
        return false;

    if (!insuranceDecisionOpen || insuranceAlreadyTaken)
        return false;

    return dealerUpCard.isAce();
}

bool BlackjackRules::canSurrender(
    const Hand& hand,
    const HandState& state,
    bool dealerPeekComplete,
    bool dealerHasBlackjack
) const noexcept {
    if (config_.surrender == SurrenderType::None)
        return false;

    if (state.fromSplit || state.hasActed)
        return false;

    if (hand.size() != 2)
        return false;

    if (dealerHasBlackjack)
        return false;

    if (config_.surrender == SurrenderType::Early) {
        return !dealerPeekComplete;
    }

    return dealerPeekComplete;
}

HandOutcome BlackjackRules::compareHands(
    const Hand& playerHand,
    const Hand& dealerHand,
    const HandState& playerState
) const noexcept {
    const bool playerBlackjack = isNaturalBlackjack(playerHand, playerState);
    const bool dealerBlackjack = dealerHand.isBlackjack();

    if (playerBlackjack && dealerBlackjack)
        return HandOutcome::Push;

    if (dealerBlackjack)
        return HandOutcome::DealerBlackjack;

    if (playerHand.isBust())
        return HandOutcome::PlayerBust;

    if (playerBlackjack)
        return HandOutcome::PlayerBlackjack;

    if (dealerHand.isBust())
        return HandOutcome::DealerBust;

    if (playerHand.value() > dealerHand.value())
        return HandOutcome::PlayerWin;

    if (playerHand.value() < dealerHand.value())
        return HandOutcome::DealerWin;

    return HandOutcome::Push;
}

double BlackjackRules::blackjackProfitMultiplier() const noexcept {
    return config_.blackjackProfitMultiplier;
}

double BlackjackRules::insuranceProfitMultiplier() const noexcept {
    return config_.insuranceProfitMultiplier;
}

double BlackjackRules::surrenderRefundFraction() const noexcept {
    return config_.surrenderRefundFraction;
}

const BlackjackConfig& BlackjackRules::config() const noexcept {
    return config_;
}

}  // namespace core
