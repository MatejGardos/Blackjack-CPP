#pragma once

#include <catch2/catch_test_macros.hpp>

#include "core/blackjackRules.hpp"
#include "core/card.hpp"
#include "core/deck.hpp"
#include "core/game.hpp"
#include "core/hand.hpp"

#include <initializer_list>
#include <vector>

using namespace core;

namespace test {

inline Card card(Rank rank, Suit suit = Suit::Spades) {
    return Card{ suit, rank };
}

inline Hand handOf(std::initializer_list<Rank> ranks) {
    Hand hand;

    for (Rank rank : ranks)
        hand.addCard(card(rank));

    return hand;
}

inline BlackjackConfig tableConfig() {
    BlackjackConfig config;
    config.reshuffleBelow = 0;

    return config;
}

inline Game gameWith(
    std::initializer_list<Rank> drawOrder,
    BlackjackConfig config = tableConfig(),
    int credits = 500
) {
    std::vector<Card> cards;

    for (Rank rank : drawOrder)
        cards.push_back(card(rank));

    return Game(config, credits, Deck::stacked(cards));
}

inline void betAndDeal(Game& game, int bet) {
    REQUIRE(game.addToWager(bet));
    REQUIRE(game.startRound());
}

}  // namespace test
