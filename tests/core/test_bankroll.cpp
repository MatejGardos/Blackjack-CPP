#include "helpers.hpp"

#include <limits>

TEST_CASE("A new bankroll", "[bankroll]") {
    SECTION("starts with the given credits") {
        const Bankroll bankroll(500);

        CHECK(bankroll.balance() == 500);
        CHECK(bankroll.wager() == 0);
        CHECK(bankroll.totalCredits() == 500);
    }

    SECTION("never starts negative") {
        CHECK(Bankroll(-50).balance() == 0);
    }
}

TEST_CASE("Betting moves credits from the balance to the wager", "[bankroll]") {
    Bankroll bankroll(100);

    SECTION("a valid bet") {
        REQUIRE(bankroll.addToWager(30));
        REQUIRE(bankroll.addToWager(20));

        CHECK(bankroll.balance() == 50);
        CHECK(bankroll.wager() == 50);
        CHECK(bankroll.totalCredits() == 100);
    }

    SECTION("zero and negative bets are rejected") {
        CHECK_FALSE(bankroll.addToWager(0));
        CHECK_FALSE(bankroll.addToWager(-10));
        CHECK(bankroll.balance() == 100);
    }

    SECTION("you can't bet more than you have") {
        CHECK_FALSE(bankroll.addToWager(101));
        CHECK(bankroll.balance() == 100);
        CHECK(bankroll.wager() == 0);
    }

    SECTION("clearing returns the wager") {
        bankroll.addToWager(40);

        CHECK(bankroll.clearWager());
        CHECK(bankroll.balance() == 100);
        CHECK(bankroll.wager() == 0);
    }

    SECTION("clearing with no wager does nothing") {
        CHECK_FALSE(bankroll.clearWager());
    }
}

TEST_CASE("Settling a round", "[bankroll]") {
    Bankroll bankroll(100);
    REQUIRE(bankroll.addToWager(20));

    SECTION("win returns the stake plus profit") {
        REQUIRE(bankroll.settleWin(20));

        CHECK(bankroll.balance() == 120);
        CHECK(bankroll.wager() == 0);
    }

    SECTION("push returns the stake") {
        REQUIRE(bankroll.settlePush());

        CHECK(bankroll.balance() == 100);
    }

    SECTION("loss forfeits the stake") {
        REQUIRE(bankroll.settleLoss());

        CHECK(bankroll.balance() == 80);
        CHECK(bankroll.wager() == 0);
    }

    SECTION("surrender returns half the stake") {
        REQUIRE(bankroll.settleSurrender());

        CHECK(bankroll.balance() == 90);
    }

    SECTION("an arbitrary payout") {
        REQUIRE(bankroll.settleRound(50));

        CHECK(bankroll.balance() == 130);
        CHECK(bankroll.wager() == 0);
    }

    SECTION("negative payouts and profits are rejected") {
        CHECK_FALSE(bankroll.settleRound(-1));
        CHECK_FALSE(bankroll.settleWin(-5));

        CHECK(bankroll.wager() == 20);
        CHECK(bankroll.balance() == 80);
    }

    SECTION("a round can only be settled once") {
        REQUIRE(bankroll.settleLoss());

        CHECK_FALSE(bankroll.settleRound(10));
        CHECK_FALSE(bankroll.settlePush());
    }
}

TEST_CASE("Surrendering an odd wager rounds fails", "[bankroll]") {
    Bankroll bankroll(100);
    REQUIRE(bankroll.addToWager(15));
}

TEST_CASE("Nothing can be settled without a wager", "[bankroll]") {
    Bankroll bankroll(100);

    CHECK_FALSE(bankroll.settleWin(10));
    CHECK_FALSE(bankroll.settlePush());
    CHECK_FALSE(bankroll.settleLoss());
    CHECK_FALSE(bankroll.settleSurrender());
    CHECK_FALSE(bankroll.settleRound(10));

    CHECK(bankroll.balance() == 100);
}

TEST_CASE("Integer overflow is refused instead of wrapping", "[bankroll]") {
    constexpr int max = std::numeric_limits<int>::max();

    Bankroll bankroll(max);
    REQUIRE(bankroll.addToWager(10));

    CHECK_FALSE(bankroll.settleRound(max));
    CHECK_FALSE(bankroll.settleWin(max));

    CHECK(bankroll.wager() == 10);
    CHECK(bankroll.balance() == max - 10);
}

TEST_CASE("Rebuying", "[bankroll]") {
    Bankroll bankroll(0);

    SECTION("adds credits") {
        REQUIRE(bankroll.rebuy(500));

        CHECK(bankroll.balance() == 500);
    }

    SECTION("rejects non-positive amounts") {
        CHECK_FALSE(bankroll.rebuy(0));
        CHECK_FALSE(bankroll.rebuy(-5));
    }

    SECTION("isn't allowed while a wager is on the table") {
        bankroll.rebuy(100);
        bankroll.addToWager(10);

        CHECK_FALSE(bankroll.rebuy(100));
    }

    SECTION("refuses to overflow") {
        Bankroll rich(std::numeric_limits<int>::max());

        CHECK_FALSE(rich.rebuy(1));
    }
}
