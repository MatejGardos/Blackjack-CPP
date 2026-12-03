#include "core/game.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace core {

Game::Game(BlackjackConfig config, int startingCredits, Deck deck)
    : deck_(std::move(deck)),
      rules_(config),
      bankroll_(startingCredits),
      startingCredits_(std::max(startingCredits, 0)) {}

RoundPhase Game::phase() const noexcept {
    return phase_;
}

bool Game::isBettingPhase() const noexcept {
    return phase_ == RoundPhase::Ready || phase_ == RoundPhase::RoundOver;
}

bool Game::canStartRound() const noexcept {
    return isBettingPhase() && bankroll_.wager() >= MINIMUM_BET;
}

bool Game::startRound() {
    if (!canStartRound())
        return false;

    resetRound();

    if (static_cast<int>(deck_.remaining()) < rules_.config().reshuffleBelow) {
        deck_.reset();
        deck_.shuffle();
    }

    PlayerHand initial;
    initial.wager = bankroll_.wager();
    playerHands_.push_back(std::move(initial));

    dealOpeningCards();

    phase_ = RoundPhase::PlayerTurn;

    if (canOfferInsurance()) {
        phase_ = RoundPhase::Insurance;
        return true;
    }

    checkInitialBlackjack();
    return true;
}

void Game::resetRound() {
    if (!isBettingPhase())
        return;

    playerHands_.clear();
    dealerHand_.clear();

    activeHandIndex_ = 0;
    roundNet_ = 0;
    roundPayout_ = 0;
    insuranceBet_ = 0;
    insurancePayout_ = 0;

    dealerPeekComplete_ = false;
    dealerHasBlackjack_ = false;

    phase_ = RoundPhase::Ready;
}

void Game::dealOpeningCards() {
    Hand& player = playerHands_.front().hand;

    player.addCard(drawCard());
    dealerHand_.addCard(drawCard());
    player.addCard(drawCard());
    dealerHand_.addCard(drawCard());
}

void Game::checkInitialBlackjack() {
    const PlayerHand& first = playerHands_.front();
    const bool playerBlackjack = rules_.isNaturalBlackjack(first.hand, first.state);

    if (rules_.config().surrender == SurrenderType::Early && !playerBlackjack)
        return;

    dealerPeekComplete_ = true;
    dealerHasBlackjack_ = dealerHand_.isBlackjack();

    if (dealerHasBlackjack_ || playerBlackjack)
        finishRound();
}

bool Game::peekForDealerBlackjack() {
    if (dealerPeekComplete_)
        return dealerHasBlackjack_;

    dealerPeekComplete_ = true;
    dealerHasBlackjack_ = dealerHand_.isBlackjack();

    if (dealerHasBlackjack_)
        finishRound();

    return dealerHasBlackjack_;
}

Card Game::drawCard() {
    if (deck_.remaining() == 0) {
        deck_.reset();
        deck_.shuffle();
    }

    Card card = deck_.draw();
    card.dealOrder = ++dealCounter_;
    return card;
}

bool Game::addToWager(int credits) noexcept {
    if (!isBettingPhase() || isOutOfChips())
        return false;

    return bankroll_.addToWager(credits);
}

bool Game::clearWager() noexcept {
    if (!isBettingPhase())
        return false;

    return bankroll_.clearWager();
}

bool Game::isOutOfChips() const noexcept {
    return isBettingPhase() && bankroll_.wager() == 0 && bankroll_.balance() < MINIMUM_BET;
}

int Game::rebuyAmount() const noexcept {
    return std::max(startingCredits_ - bankroll_.balance(), 0);
}

bool Game::rebuy() noexcept {
    if (!isOutOfChips())
        return false;

    const int amount = rebuyAmount();
    if (amount <= 0)
        return false;

    return bankroll_.rebuy(amount);
}

const Bankroll& Game::bankroll() const noexcept {
    return bankroll_;
}

PlayerHand* Game::activeHand() noexcept {
    return const_cast<PlayerHand*>(std::as_const(*this).activeHand());
}

const PlayerHand* Game::activeHand() const noexcept {
    if (phase_ != RoundPhase::PlayerTurn || activeHandIndex_ >= playerHands_.size())
        return nullptr;

    const PlayerHand& hand = playerHands_[activeHandIndex_];

    return hand.finished ? nullptr : &hand;
}

int Game::insuranceCost() const noexcept {
    return playerHands_.empty() ? 0 : playerHands_.front().wager / 2;
}

bool Game::canOfferInsurance() const noexcept {
    return !dealerHand_.cards().empty()
        && !playerHands_.empty()
        && insuranceCost() > 0
        && bankroll_.balance() >= insuranceCost()
        && rules_.canTakeInsurance(dealerHand_.cards().front(), true, false);
}

bool Game::canTakeInsurance() const noexcept {
    return phase_ == RoundPhase::Insurance;
}

bool Game::takeInsurance() {
    if (!canTakeInsurance())
        return false;

    const int cost = insuranceCost();
    if (!bankroll_.addToWager(cost))
        return false;

    insuranceBet_ = cost;
    return declineInsurance();
}

bool Game::declineInsurance() {
    if (phase_ != RoundPhase::Insurance)
        return false;

    phase_ = RoundPhase::PlayerTurn;
    checkInitialBlackjack();
    return true;
}

int Game::insuranceBet() const noexcept {
    return insuranceBet_;
}

int Game::insuranceNet() const noexcept {
    return phase_ == RoundPhase::RoundOver ? insurancePayout_ - insuranceBet_ : 0;
}

bool Game::canHit() const noexcept {
    const PlayerHand* hand = activeHand();

    return hand && rules_.canHit(hand->hand, hand->state);
}

bool Game::canStand() const noexcept {
    return activeHand() != nullptr;
}

bool Game::canDoubleDown() const noexcept {
    const PlayerHand* hand = activeHand();

    return hand
        && hand->wager > 0
        && rules_.canDoubleDown(hand->hand, hand->state)
        && bankroll_.balance() >= hand->wager;
}

bool Game::canSplit() const noexcept {
    const PlayerHand* hand = activeHand();

    return hand
        && hand->wager > 0
        && rules_.canSplit(hand->hand, hand->state, playerHands_.size())
        && bankroll_.balance() >= hand->wager;
}

bool Game::canSurrender() const noexcept {
    const PlayerHand* hand = activeHand();

    return hand
        && hand->wager > 0
        && !rules_.isNaturalBlackjack(hand->hand, hand->state)
        && rules_.canSurrender(hand->hand, hand->state, dealerPeekComplete_, dealerHasBlackjack_);
}

bool Game::hit() {
    if (!canHit())
        return false;

    if (peekForDealerBlackjack())
        return true;

    PlayerHand& current = *activeHand();

    current.hand.addCard(drawCard());
    current.state.hasActed = true;

    if (current.hand.isBust())
        current.outcome = HandOutcome::PlayerBust;

    if (current.hand.isBust() || current.hand.value() == 21)
        finishHand(current);

    return true;
}

bool Game::stand() {
    if (!canStand())
        return false;

    if (peekForDealerBlackjack())
        return true;

    PlayerHand& current = *activeHand();

    current.state.hasActed = true;
    finishHand(current);

    return true;
}

bool Game::doubleDown() {
    if (!canDoubleDown())
        return false;

    if (peekForDealerBlackjack())
        return true;

    PlayerHand& current = *activeHand();

    if (!bankroll_.addToWager(current.wager))
        return false;

    current.wager *= 2;
    current.state.hasActed = true;
    current.state.doubledDown = true;

    current.hand.addCard(drawCard());

    if (current.hand.isBust())
        current.outcome = HandOutcome::PlayerBust;

    finishHand(current);

    return true;
}

bool Game::split() {
    if (!canSplit())
        return false;

    if (peekForDealerBlackjack())
        return true;

    const std::size_t index = activeHandIndex_;
    const int stake = playerHands_[index].wager;

    if (!bankroll_.addToWager(stake))
        return false;

    PlayerHand second;
    second.wager = stake;

    PlayerHand& first = playerHands_[index];

    second.hand.addCard(first.hand.removeCard(1));

    for (PlayerHand* h : { &first, &second })
        h->state.fromSplit = true;

    playerHands_.insert(playerHands_.begin() + static_cast<std::ptrdiff_t>(index) + 1, std::move(second));

    playerHands_[index].hand.addCard(drawCard());
    playerHands_[index + 1].hand.addCard(drawCard());

    return true;
}

bool Game::surrender() {
    if (!canSurrender())
        return false;

    PlayerHand& current = *activeHand();

    current.state.hasActed = true;
    current.outcome = HandOutcome::Surrender;
    current.finished = true;

    finishRound();

    return true;
}

void Game::finishHand(PlayerHand& hand) {
    hand.finished = true;

    advanceToNextHand();
}

void Game::advanceToNextHand() {
    for (std::size_t i = activeHandIndex_ + 1; i < playerHands_.size(); i++) {
        if (!playerHands_[i].finished) {
            activeHandIndex_ = i;
            return;
        }
    }

    playDealerTurn();
}

void Game::playDealerTurn() {
    dealerRevealOrder_ = dealCounter_;
    phase_ = RoundPhase::DealerTurn;

    const bool anyHandUndecided = std::any_of(
        playerHands_.begin(),
        playerHands_.end(),
        [](const PlayerHand& hand) { return !hand.outcome.has_value(); }
    );

    if (anyHandUndecided && !peekForDealerBlackjack()) {
        while (rules_.dealerShouldHit(dealerHand_))
            dealerHand_.addCard(drawCard());
    }

    finishRound();
}

int Game::payoutFor(const PlayerHand& hand, HandOutcome outcome) const {
    const long long wager = hand.wager;
    long long returned = 0;

    switch (outcome) {
        case HandOutcome::PlayerBlackjack:
            returned = wager + std::llround(static_cast<double>(wager) * rules_.blackjackProfitMultiplier());
            break;

        case HandOutcome::PlayerWin:
        case HandOutcome::DealerBust:
            returned = wager * 2;
            break;

        case HandOutcome::Push:
            returned = wager;
            break;

        case HandOutcome::Surrender:
            returned = static_cast<long long>(std::floor(static_cast<double>(wager) * rules_.surrenderRefundFraction()));
            break;

        case HandOutcome::DealerBlackjack:
        case HandOutcome::DealerWin:
        case HandOutcome::PlayerBust:
            break;
    }

    if (returned > std::numeric_limits<int>::max())
        throw std::overflow_error("Payout exceeds supported credits");

    return static_cast<int>(returned);
}

void Game::settleHands() {
    long long totalReturned = 0;
    long long totalStaked = 0;

    for (PlayerHand& player : playerHands_) {
        if (!player.outcome.has_value())
            player.outcome = rules_.compareHands(player.hand, dealerHand_, player.state);

        player.payout = payoutFor(player, *player.outcome);

        totalReturned += player.payout;
        totalStaked += player.wager;
    }

    if (insuranceBet_ > 0) {
        if (dealerHand_.isBlackjack()) {
            const long long profit = std::llround(static_cast<double>(insuranceBet_) * rules_.insuranceProfitMultiplier());
            insurancePayout_ = static_cast<int>(insuranceBet_ + profit);
        }

        totalReturned += insurancePayout_;
        totalStaked += insuranceBet_;
    }

    if (totalReturned > std::numeric_limits<int>::max())
        throw std::overflow_error("Combined round payout exceeds supported credits");

    if (!bankroll_.settleRound(static_cast<int>(totalReturned)))
        throw std::logic_error("Failed to settle blackjack round");

    roundPayout_ = static_cast<int>(totalReturned);
    roundNet_ = static_cast<int>(totalReturned - totalStaked);
}

void Game::finishRound() {
    if (phase_ == RoundPhase::RoundOver)
        return;

    if (phase_ != RoundPhase::DealerTurn)
        dealerRevealOrder_ = dealCounter_;

    settleHands();

    phase_ = RoundPhase::RoundOver;
}

const std::vector<PlayerHand>& Game::playerHands() const noexcept {
    return playerHands_;
}

const PlayerHand& Game::activePlayerHand() const noexcept {
    static const PlayerHand emptyHand{};

    if (activeHandIndex_ >= playerHands_.size())
        return emptyHand;

    return playerHands_[activeHandIndex_];
}

std::size_t Game::activeHandIndex() const noexcept {
    return activeHandIndex_;
}

const Hand& Game::dealerHand() const noexcept {
    return dealerHand_;
}

bool Game::dealerHoleCardHidden() const noexcept {
    return phase_ == RoundPhase::Insurance || phase_ == RoundPhase::PlayerTurn;
}

int Game::roundNet() const noexcept {
    return roundNet_;
}

int Game::roundPayout() const noexcept {
    return roundPayout_;
}

int Game::lastDealOrder() const noexcept {
    return dealCounter_;
}

int Game::dealerRevealOrder() const noexcept {
    return dealerRevealOrder_;
}

int Game::deckBackVariant() const noexcept {
    return deck_.backVariant();
}

std::size_t Game::deckRemaining() const noexcept {
    return deck_.remaining();
}

}  // namespace core
