#include "ui/logic/dealPacer.hpp"

namespace ui {

DealPacer::DealPacer(float secondsPerStep) : secondsPerStep_(secondsPerStep), timer_(secondsPerStep) {}

bool DealPacer::holeCardDue(const core::Game& game) const noexcept {
    return game.phase() == core::RoundPhase::RoundOver && !holeFlipped_;
}

void DealPacer::update(float deltaSeconds, const core::Game& game) {
    if (game.phase() != core::RoundPhase::RoundOver)
        holeFlipped_ = false;

    const int next = revealed_ + 1;
    const bool cardWaiting = next <= game.lastDealOrder();

    if (!cardWaiting && !holeCardDue(game)) {
        timer_ = secondsPerStep_;
        return;
    }

    timer_ += deltaSeconds;
    if (timer_ < secondsPerStep_)
        return;

    timer_ = 0.0f;

    if (holeCardDue(game) && (!cardWaiting || next > game.dealerRevealOrder())) {
        holeFlipped_ = true;
        return;
    }

    revealed_ = next;
}

bool DealPacer::isVisible(const core::Card& card) const noexcept {
    return card.dealOrder <= revealed_;
}

core::Hand DealPacer::visibleHand(const core::Hand& hand) const {
    core::Hand visible;
    for (const core::Card& card : hand.cards())
        if (isVisible(card))
            visible.addCard(card);

    return visible;
}

bool DealPacer::holeCardFaceUp(const core::Game& game) const noexcept {
    return game.phase() == core::RoundPhase::RoundOver && holeFlipped_;
}

bool DealPacer::isBusy(const core::Game& game) const noexcept {
    return revealed_ < game.lastDealOrder() || holeCardDue(game);
}

}  // namespace ui