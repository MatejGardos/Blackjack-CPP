#include "helpers.hpp"

#include "ui/logic/dealPacer.hpp"

using test::betAndDeal;
using test::gameWith;

namespace {

constexpr float kStep = 1.0f;

int visiblePlayerCards(const ui::DealPacer& pacer, const Game& game) {
    return static_cast<int>(pacer.visibleHand(game.playerHands().front().hand).size());
}

int visibleDealerCards(const ui::DealPacer& pacer, const Game& game) {
    return static_cast<int>(pacer.visibleHand(game.dealerHand()).size());
}

}  // namespace

TEST_CASE("Nothing is busy before the first deal", "[pacer]") {
    Game game = gameWith({});
    ui::DealPacer pacer(kStep);

    pacer.update(0.0f, game);

    CHECK_FALSE(pacer.isBusy(game));
}

TEST_CASE("The opening deal appears one card per step, in dealing order", "[pacer]") {
    Game game = gameWith({ Rank::Ten, Rank::Nine, Rank::Seven, Rank::Eight });
    betAndDeal(game, 50);

    ui::DealPacer pacer(kStep);

    SECTION("the first card shows up straight away") {
        pacer.update(0.0f, game);

        CHECK(visiblePlayerCards(pacer, game) == 1);
        CHECK(visibleDealerCards(pacer, game) == 0);
        CHECK(pacer.isBusy(game));
    }

    SECTION("then one more each step: player, dealer, player, dealer") {
        pacer.update(0.0f, game);
        CHECK(visiblePlayerCards(pacer, game) == 1);
        CHECK(visibleDealerCards(pacer, game) == 0);

        pacer.update(kStep * 0.5f, game);
        CHECK(visibleDealerCards(pacer, game) == 0);

        pacer.update(kStep * 0.5f, game);
        CHECK(visiblePlayerCards(pacer, game) == 1);
        CHECK(visibleDealerCards(pacer, game) == 1);

        pacer.update(kStep, game);
        CHECK(visiblePlayerCards(pacer, game) == 2);
        CHECK(visibleDealerCards(pacer, game) == 1);

        pacer.update(kStep, game);
        CHECK(visiblePlayerCards(pacer, game) == 2);
        CHECK(visibleDealerCards(pacer, game) == 2);

        CHECK_FALSE(pacer.isBusy(game));
    }

    SECTION("a long frame still only reveals one card") {
        pacer.update(0.0f, game);
        pacer.update(100.0f, game);

        CHECK(visiblePlayerCards(pacer, game) + visibleDealerCards(pacer, game) == 2);
    }
}

TEST_CASE("The hole card stays face down during the player's turn", "[pacer]") {
    Game game = gameWith({ Rank::Ten, Rank::Nine, Rank::Seven, Rank::Eight });
    betAndDeal(game, 50);

    ui::DealPacer pacer(kStep);
    for (int i = 0; i < 6; i++)
        pacer.update(kStep, game);

    CHECK_FALSE(pacer.isBusy(game));
    CHECK_FALSE(pacer.holeCardFaceUp(game));
}

TEST_CASE("A hit card appears immediately once the table is idle", "[pacer]") {
    Game game = gameWith({ Rank::Two, Rank::Nine, Rank::Three, Rank::Eight, Rank::Four });
    betAndDeal(game, 50);

    ui::DealPacer pacer(kStep);
    for (int i = 0; i < 6; i++)
        pacer.update(kStep, game);

    REQUIRE(game.hit());
    REQUIRE(visiblePlayerCards(pacer, game) == 2);
    CHECK(pacer.isBusy(game));

    pacer.update(0.0f, game);

    CHECK(visiblePlayerCards(pacer, game) == 3);
    CHECK_FALSE(pacer.isBusy(game));
}

TEST_CASE("After standing, the hole card turns over before the dealer draws", "[pacer]") {
    Game game = gameWith({ Rank::Ten, Rank::Ten, Rank::Nine, Rank::Six, Rank::Two });
    betAndDeal(game, 50);

    ui::DealPacer pacer(kStep);
    for (int i = 0; i < 6; i++)
        pacer.update(kStep, game);

    REQUIRE(game.stand());
    REQUIRE(game.phase() == RoundPhase::RoundOver);

    CHECK(pacer.isBusy(game));
    CHECK_FALSE(pacer.holeCardFaceUp(game));
    CHECK(visibleDealerCards(pacer, game) == 2);

    pacer.update(0.0f, game);  // step 1: flip the hole card
    CHECK(pacer.holeCardFaceUp(game));
    CHECK(visibleDealerCards(pacer, game) == 2);
    CHECK(pacer.isBusy(game));

    pacer.update(kStep, game);  // step 2: the dealer draws a third card
    CHECK(visibleDealerCards(pacer, game) == 3);
    CHECK_FALSE(pacer.isBusy(game));
}

TEST_CASE("A dealer blackjack flips the hole card after the opening deal", "[pacer]") {
    Game game = gameWith({ Rank::Ten, Rank::King, Rank::Nine, Rank::Ace });
    betAndDeal(game, 50);
    REQUIRE(game.phase() == RoundPhase::RoundOver);

    ui::DealPacer pacer(kStep);

    for (int i = 0; i < 4; i++)
        pacer.update(kStep, game);

    CHECK(visibleDealerCards(pacer, game) == 2);
    CHECK_FALSE(pacer.holeCardFaceUp(game));
    CHECK(pacer.isBusy(game));

    pacer.update(kStep, game);

    CHECK(pacer.holeCardFaceUp(game));
    CHECK_FALSE(pacer.isBusy(game));
}

TEST_CASE("The next round starts with the hole card face down again", "[pacer]") {
    Game game = gameWith({
        Rank::Ten, Rank::Ten, Rank::Nine, Rank::Seven,
        Rank::Ten, Rank::Nine, Rank::Eight, Rank::Seven
    });
    betAndDeal(game, 50);

    ui::DealPacer pacer(kStep);
    for (int i = 0; i < 6; i++)
        pacer.update(kStep, game);

    REQUIRE(game.stand());
    for (int i = 0; i < 6; i++)
        pacer.update(kStep, game);

    REQUIRE(pacer.holeCardFaceUp(game));

    betAndDeal(game, 50);
    pacer.update(0.0f, game);

    CHECK_FALSE(pacer.holeCardFaceUp(game));
    CHECK(pacer.isBusy(game));
}
