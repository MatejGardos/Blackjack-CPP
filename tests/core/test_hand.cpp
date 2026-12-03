#include "helpers.hpp"

#include <stdexcept>

using test::handOf;
using test::card;

TEST_CASE("Card values", "[card]") {
    CHECK(card(Rank::Ace).blackjackValue() == 11);
    CHECK(card(Rank::Two).blackjackValue() == 2);
    CHECK(card(Rank::Nine).blackjackValue() == 9);
    CHECK(card(Rank::Ten).blackjackValue() == 10);
    CHECK(card(Rank::Jack).blackjackValue() == 10);
    CHECK(card(Rank::Queen).blackjackValue() == 10);
    CHECK(card(Rank::King).blackjackValue() == 10);

    CHECK(card(Rank::Ace).isAce());
    CHECK_FALSE(card(Rank::King).isAce());
}

TEST_CASE("An empty hand is worth nothing", "[hand]") {
    const Hand hand;

    CHECK(hand.value() == 0);
    CHECK(hand.size() == 0);
    CHECK_FALSE(hand.isSoft());
    CHECK_FALSE(hand.isBust());
    CHECK_FALSE(hand.isBlackjack());
}

TEST_CASE("Hand totals", "[hand]") {
    CHECK(handOf({ Rank::Ten, Rank::Seven }).value() == 17);
    CHECK(handOf({ Rank::King, Rank::Queen }).value() == 20);
    CHECK(handOf({ Rank::Two, Rank::Three, Rank::Four }).value() == 9);
}

TEST_CASE("Aces count as 11 until that would bust the hand", "[hand]") {
    SECTION("a single ace is soft") {
        const Hand hand = handOf({ Rank::Ace, Rank::Six });

        CHECK(hand.value() == 17);
        CHECK(hand.isSoft());
    }

    SECTION("the ace drops to 1 when needed, making the hand hard") {
        const Hand hand = handOf({ Rank::Ace, Rank::Six, Rank::Ten });

        CHECK(hand.value() == 17);
        CHECK_FALSE(hand.isSoft());
    }

    SECTION("two aces are 12, not 22") {
        const Hand hand = handOf({ Rank::Ace, Rank::Ace });

        CHECK(hand.value() == 12);
        CHECK(hand.isSoft());
    }

    SECTION("only as many aces are demoted as necessary") {
        const Hand hand = handOf({ Rank::Ace, Rank::Ace, Rank::Nine });

        CHECK(hand.value() == 21);
        CHECK(hand.isSoft());
    }

    SECTION("four aces") {
        const Hand hand = handOf({ Rank::Ace, Rank::Ace, Rank::Ace, Rank::Ace });

        CHECK(hand.value() == 14);
        CHECK(hand.isSoft());
    }

    SECTION("every ace demoted") {
        const Hand hand = handOf({ Rank::Ace, Rank::Ace, Rank::Ten, Rank::Ten });

        CHECK(hand.value() == 22);
        CHECK(hand.isBust());
        CHECK_FALSE(hand.isSoft());
    }
}

TEST_CASE("Bust", "[hand]") {
    CHECK_FALSE(handOf({ Rank::King, Rank::Queen, Rank::Ace }).isBust());  // 21
    CHECK(handOf({ Rank::King, Rank::Queen, Rank::Two }).isBust());        // 22
}

TEST_CASE("Only a two-card 21 is a blackjack", "[hand]") {
    CHECK(handOf({ Rank::Ace, Rank::King }).isBlackjack());
    CHECK(handOf({ Rank::Jack, Rank::Ace }).isBlackjack());

    CHECK_FALSE(handOf({ Rank::Seven, Rank::Seven, Rank::Seven }).isBlackjack());
    CHECK_FALSE(handOf({ Rank::Ace, Rank::Five, Rank::Five }).isBlackjack());
    CHECK_FALSE(handOf({ Rank::Ten, Rank::Nine }).isBlackjack());
}

TEST_CASE("Removing and clearing cards", "[hand]") {
    Hand hand = handOf({ Rank::Five, Rank::Six, Rank::Seven });

    SECTION("removeCard returns the card and shrinks the hand") {
        const Card removed = hand.removeCard(1);

        CHECK(removed.rank == Rank::Six);
        CHECK(hand.size() == 2);
        CHECK(hand.value() == 12);
    }

    SECTION("removeCard rejects a bad index") {
        CHECK_THROWS_AS(hand.removeCard(3), std::out_of_range);
        CHECK(hand.size() == 3);
    }

    SECTION("clear empties the hand") {
        hand.clear();

        CHECK(hand.size() == 0);
        CHECK(hand.value() == 0);
    }
}
