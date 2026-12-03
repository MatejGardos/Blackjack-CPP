#include "helpers.hpp"

#include "ui/logic/roundText.hpp"

namespace {

PlayerHand settled(HandOutcome outcome, int wager, int payout) {
    PlayerHand hand;
    hand.outcome = outcome;
    hand.wager = wager;
    hand.payout = payout;

    return hand;
}

}  // namespace

TEST_CASE("Net amounts are formatted with a sign", "[roundText]") {
    CHECK(ui::formatNet(75) == "+75");
    CHECK(ui::formatNet(-20) == "-20");
    CHECK(ui::formatNet(0) == "0");
}

TEST_CASE("Round result for a single hand", "[roundText]") {
    SECTION("blackjack") {
        const auto result = ui::roundResult({ settled(HandOutcome::PlayerBlackjack, 50, 125) }, 75);

        CHECK(result.text == "BLACKJACK +75");
        CHECK(result.tone == ui::ResultTone::Win);
    }

    SECTION("dealer bust") {
        const auto result = ui::roundResult({ settled(HandOutcome::DealerBust, 50, 100) }, 50);

        CHECK(result.text == "DEALER BUST +50");
        CHECK(result.tone == ui::ResultTone::Win);
    }

    SECTION("bust") {
        const auto result = ui::roundResult({ settled(HandOutcome::PlayerBust, 50, 0) }, -50);

        CHECK(result.text == "BUST -50");
        CHECK(result.tone == ui::ResultTone::Lose);
    }

    SECTION("dealer blackjack") {
        const auto result = ui::roundResult({ settled(HandOutcome::DealerBlackjack, 50, 0) }, -50);

        CHECK(result.text == "DEALER BLACKJACK -50");
        CHECK(result.tone == ui::ResultTone::Lose);
    }

    SECTION("a push has no amount") {
        const auto result = ui::roundResult({ settled(HandOutcome::Push, 50, 50) }, 0);

        CHECK(result.text == "PUSH");
        CHECK(result.tone == ui::ResultTone::Neutral);
    }

    SECTION("surrender shows what was lost") {
        const auto result = ui::roundResult({ settled(HandOutcome::Surrender, 50, 25) }, -25);

        CHECK(result.text == "SURRENDER -25");
        CHECK(result.tone == ui::ResultTone::Lose);
    }
}

TEST_CASE("Round result for split hands summarises the whole round", "[roundText]") {
    const std::vector<PlayerHand> hands = {
        settled(HandOutcome::PlayerWin, 20, 40),
        settled(HandOutcome::DealerWin, 20, 0)
    };

    CHECK(ui::roundResult(hands, 40).text == "YOU WIN +40");
    CHECK(ui::roundResult(hands, 40).tone == ui::ResultTone::Win);

    CHECK(ui::roundResult(hands, -20).text == "YOU LOSE -20");
    CHECK(ui::roundResult(hands, -20).tone == ui::ResultTone::Lose);

    CHECK(ui::roundResult(hands, 0).text == "EVEN");
    CHECK(ui::roundResult(hands, 0).tone == ui::ResultTone::Neutral);
}

TEST_CASE("There is no result before the round is decided", "[roundText]") {
    CHECK(ui::roundResult({}, 0).text.empty());
    CHECK(ui::roundResult({ PlayerHand{} }, 0).text.empty());
    CHECK(ui::handResult(PlayerHand{}).text.empty());
}

TEST_CASE("Per-hand labels", "[roundText]") {
    CHECK(ui::handResult(settled(HandOutcome::PlayerWin, 20, 40)).text == "WIN +20");
    CHECK(ui::handResult(settled(HandOutcome::DealerBust, 20, 40)).text == "WIN +20");
    CHECK(ui::handResult(settled(HandOutcome::DealerWin, 20, 0)).text == "LOSE -20");
    CHECK(ui::handResult(settled(HandOutcome::PlayerBust, 20, 0)).text == "BUST -20");
    CHECK(ui::handResult(settled(HandOutcome::Push, 20, 20)).text == "PUSH");

    CHECK(ui::handResult(settled(HandOutcome::PlayerWin, 20, 40)).tone == ui::ResultTone::Win);
    CHECK(ui::handResult(settled(HandOutcome::DealerWin, 20, 0)).tone == ui::ResultTone::Lose);
    CHECK(ui::handResult(settled(HandOutcome::Push, 20, 20)).tone == ui::ResultTone::Neutral);
}

TEST_CASE("Insurance is mentioned when it paid out", "[roundText]") {
    const std::vector<PlayerHand> hands = { settled(HandOutcome::DealerBlackjack, 100, 0) };

    CHECK(ui::roundResult(hands, 0, true).text == "DEALER BLACKJACK (INSURED)");
    CHECK(ui::roundResult(hands, -100, false).text == "DEALER BLACKJACK -100");
}
