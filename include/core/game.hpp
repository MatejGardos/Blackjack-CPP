#pragma once

#include "core/bankroll.hpp"
#include "core/blackjackRules.hpp"
#include "core/deck.hpp"
#include "core/hand.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace core {

enum class RoundPhase {
    Ready,
    Insurance,
    PlayerTurn,
    DealerTurn,
    RoundOver
};

struct PlayerHand {
    Hand hand;
    HandState state{};
    int wager = 0;
    bool finished = false;
    std::optional<HandOutcome> outcome;

    int payout = 0;

    int net() const noexcept { return payout - wager; }
};

class Game {
public:
    static constexpr int MINIMUM_BET = 10;

    explicit Game(BlackjackConfig config = {}, int startingCredits = 500, Deck deck = Deck{});

    RoundPhase phase() const noexcept;
    bool isBettingPhase() const noexcept;
    bool canStartRound() const noexcept;
    bool startRound();
    void resetRound();

    bool addToWager(int credits) noexcept;
    bool clearWager() noexcept;

    bool isOutOfChips() const noexcept;
    int rebuyAmount() const noexcept;
    bool rebuy() noexcept;

    const Bankroll& bankroll() const noexcept;

    bool hit();
    bool stand();
    bool doubleDown();
    bool split();
    bool surrender();

    bool canTakeInsurance() const noexcept;
    int insuranceCost() const noexcept;
    bool takeInsurance();
    bool declineInsurance();

    int insuranceBet() const noexcept;
    int insuranceNet() const noexcept; 

    bool canHit() const noexcept;
    bool canStand() const noexcept;
    bool canDoubleDown() const noexcept;
    bool canSplit() const noexcept;
    bool canSurrender() const noexcept;

    const std::vector<PlayerHand>& playerHands() const noexcept;
    const PlayerHand& activePlayerHand() const noexcept;
    std::size_t activeHandIndex() const noexcept;

    const Hand& dealerHand() const noexcept;
    bool dealerHoleCardHidden() const noexcept;

    int roundNet() const noexcept;
    int roundPayout() const noexcept;

    int lastDealOrder() const noexcept;
    int dealerRevealOrder() const noexcept;

    int deckBackVariant() const noexcept;
    std::size_t deckRemaining() const noexcept;

private:
    Deck deck_;
    BlackjackRules rules_;
    Bankroll bankroll_;
    int startingCredits_;

    std::vector<PlayerHand> playerHands_;
    Hand dealerHand_;
    std::size_t activeHandIndex_ = 0;

    RoundPhase phase_ = RoundPhase::Ready;
    int roundNet_ = 0;
    int roundPayout_ = 0;
    int insuranceBet_ = 0;
    int insurancePayout_ = 0;
    int dealCounter_ = 0;
    int dealerRevealOrder_ = 0;

    bool dealerPeekComplete_ = false;
    bool dealerHasBlackjack_ = false;

    PlayerHand* activeHand() noexcept;
    const PlayerHand* activeHand() const noexcept;

    Card drawCard();
    void dealOpeningCards();
    void checkInitialBlackjack();

    bool peekForDealerBlackjack();

    void finishHand(PlayerHand& hand);
    void advanceToNextHand();
    void playDealerTurn();
    void finishRound();

    bool canOfferInsurance() const noexcept;

    int payoutFor(const PlayerHand& hand, HandOutcome outcome) const;
    void settleHands();
};

}  // namespace core
