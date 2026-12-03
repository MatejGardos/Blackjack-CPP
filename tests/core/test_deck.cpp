#include "helpers.hpp"

#include <algorithm>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

std::vector<Card> drawAll(Deck& deck) {
    std::vector<Card> cards;

    while (deck.remaining() > 0)
        cards.push_back(deck.draw());

    return cards;
}

}  // namespace

TEST_CASE("A new deck holds the 52 distinct cards", "[deck]") {
    Deck deck(1u);

    REQUIRE(deck.remaining() == 52);

    std::set<std::pair<int, int>> seen;
    for (const Card& card : drawAll(deck))
        seen.insert({ static_cast<int>(card.suit), static_cast<int>(card.rank) });

    CHECK(seen.size() == 52);
    CHECK(deck.remaining() == 0);
}

TEST_CASE("Drawing from an empty deck throws", "[deck]") {
    Deck deck(1u);
    drawAll(deck);

    CHECK_THROWS_AS(deck.draw(), std::out_of_range);
}

TEST_CASE("reset restores all 52 cards", "[deck]") {
    Deck deck(1u);

    deck.draw();
    deck.draw();
    REQUIRE(deck.remaining() == 50);

    deck.reset();

    CHECK(deck.remaining() == 52);
}

TEST_CASE("The same seed gives the same order", "[deck]") {
    Deck a(42u);
    Deck b(42u);
    Deck c(43u);

    const auto first = drawAll(a);
    const auto second = drawAll(b);
    const auto third = drawAll(c);

    auto sameCards = [](const std::vector<Card>& x, const std::vector<Card>& y) {
        return std::equal(x.begin(), x.end(), y.begin(), y.end(), [](const Card& l, const Card& r) {
            return l.suit == r.suit && l.rank == r.rank;
        });
    };

    CHECK(sameCards(first, second));
    CHECK_FALSE(sameCards(first, third));
}

TEST_CASE("A stacked deck deals in the order given", "[deck]") {
    Deck deck = Deck::stacked({
        test::card(Rank::Ace),
        test::card(Rank::Five),
        test::card(Rank::King)
    });

    REQUIRE(deck.remaining() == 3);

    CHECK(deck.draw().rank == Rank::Ace);
    CHECK(deck.draw().rank == Rank::Five);
    CHECK(deck.draw().rank == Rank::King);
    CHECK_THROWS_AS(deck.draw(), std::out_of_range);
}

TEST_CASE("The card back is one of the four colours", "[deck]") {
    for (std::uint32_t seed = 0; seed < 20; seed++) {
        Deck deck(seed);

        const int variant = deck.backVariant();

        CHECK(variant >= 0);
        CHECK(variant <= 6);
        CHECK(variant % 2 == 0);
    }
}
