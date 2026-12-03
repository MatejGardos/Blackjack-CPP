#include "helpers.hpp"

using test::card;
using test::handOf;

namespace {

HandState fresh() { return HandState{}; }

HandState afterSplit() {
    HandState state;
    state.fromSplit = true;

    return state;
}

HandState afterActing() {
    HandState state;
    state.hasActed = true;

    return state;
}

}  // namespace

TEST_CASE("Natural blackjack excludes split hands", "[rules]") {
    const BlackjackRules rules;
    const Hand blackjack = handOf({ Rank::Ace, Rank::King });

    CHECK(rules.isNaturalBlackjack(blackjack, fresh()));
    CHECK_FALSE(rules.isNaturalBlackjack(blackjack, afterSplit()));
    CHECK_FALSE(rules.isNaturalBlackjack(handOf({ Rank::Ten, Rank::Nine }), fresh()));
}

TEST_CASE("The dealer's drawing rule", "[rules]") {
    BlackjackConfig standOnSoft17;
    standOnSoft17.dealerHitsSoft17 = false;

    BlackjackConfig hitSoft17;
    hitSoft17.dealerHitsSoft17 = true;

    const Hand hard16 = handOf({ Rank::Ten, Rank::Six });
    const Hand hard17 = handOf({ Rank::Ten, Rank::Seven });
    const Hand soft17 = handOf({ Rank::Ace, Rank::Six });
    const Hand soft18 = handOf({ Rank::Ace, Rank::Seven });
    const Hand hard20 = handOf({ Rank::King, Rank::Queen });

    SECTION("always hits below 17 and stands above it") {
        for (const BlackjackConfig& config : { standOnSoft17, hitSoft17 }) {
            const BlackjackRules rules(config);

            CHECK(rules.dealerShouldHit(hard16));
            CHECK(rules.dealerShouldHit(handOf({ Rank::Two, Rank::Three })));
            CHECK_FALSE(rules.dealerShouldHit(hard17));
            CHECK_FALSE(rules.dealerShouldHit(soft18));
            CHECK_FALSE(rules.dealerShouldHit(hard20));
        }
    }

    SECTION("stands on soft 17 by default") {
        CHECK_FALSE(BlackjackRules(standOnSoft17).dealerShouldHit(soft17));
    }

    SECTION("hits soft 17 when the table says so, but not hard 17") {
        const BlackjackRules rules(hitSoft17);

        CHECK(rules.dealerShouldHit(soft17));
        CHECK_FALSE(rules.dealerShouldHit(hard17));
    }
}

TEST_CASE("Hitting", "[rules]") {
    const BlackjackRules rules;

    CHECK(rules.canHit(handOf({ Rank::Ten, Rank::Six }), fresh()));

    SECTION("not on 21 or bust") {
        CHECK_FALSE(rules.canHit(handOf({ Rank::Ten, Rank::Five, Rank::Six }), fresh()));
        CHECK_FALSE(rules.canHit(handOf({ Rank::Ten, Rank::Five, Rank::King }), fresh()));
    }

    SECTION("not after doubling down") {
        HandState state;
        state.doubledDown = true;

        CHECK_FALSE(rules.canHit(handOf({ Rank::Five, Rank::Six, Rank::Two }), state));
    }
}

TEST_CASE("Doubling down", "[rules]") {
    const Hand eleven = handOf({ Rank::Five, Rank::Six });

    SECTION("allowed on the first two cards") {
        CHECK(BlackjackRules().canDoubleDown(eleven, fresh()));
    }

    SECTION("not allowed even when the player has acted") {
        CHECK_FALSE(BlackjackRules().canDoubleDown(eleven, afterActing()));
    }
    
    SECTION("not allowed on 3 cards") {
        CHECK_FALSE(BlackjackRules().canDoubleDown(handOf({ Rank::Two, Rank::Three, Rank::Six }), fresh()));
    }

    SECTION("not on 21") {
        CHECK_FALSE(BlackjackRules().canDoubleDown(handOf({ Rank::Ace, Rank::King }), fresh()));
    }

    SECTION("not when the table forbids it") {
        BlackjackConfig config;
        config.allowDoubleDown = false;

        CHECK_FALSE(BlackjackRules(config).canDoubleDown(eleven, fresh()));
    }

    SECTION("after a split only if the table allows it") {
        BlackjackConfig not_allowed;
        not_allowed.allowDoubleAfterSplit = false;

        CHECK_FALSE(BlackjackRules(not_allowed).canDoubleDown(eleven, afterSplit()));
        CHECK(BlackjackRules().canDoubleDown(eleven, afterSplit()));
    }
}

TEST_CASE("Splitting", "[rules]") {
    const Hand eights = handOf({ Rank::Eight, Rank::Eight });

    SECTION("a pair can be split") {
        CHECK(BlackjackRules().canSplit(eights, fresh(), 1));
    }

    SECTION("same value cards count as a pair") {
        CHECK(BlackjackRules().canSplit(handOf({ Rank::Ten, Rank::King }), fresh(), 1));
    }

    SECTION("not after acting, or with more than two cards") {
        CHECK_FALSE(BlackjackRules().canSplit(eights, afterActing(), 1));
        CHECK_FALSE(BlackjackRules().canSplit(handOf({ Rank::Two, Rank::Two, Rank::Two }), fresh(), 1));
    }

    SECTION("not when the table forbids it") {
        BlackjackConfig config;
        config.allowSplit = false;

        CHECK_FALSE(BlackjackRules(config).canSplit(eights, fresh(), 1));
    }

    SECTION("re-splitting is on by default") {
        CHECK(BlackjackRules().canSplit(eights, afterSplit(), 2));
    }

    SECTION("re-splitting stops at the hand limit") {
        BlackjackConfig config;
        config.allowResplitting = true;
        config.maxHands = 3;

        const BlackjackRules rules(config);

        CHECK(rules.canSplit(eights, afterSplit(), 2));
        CHECK_FALSE(rules.canSplit(eights, afterSplit(), 3));
    }
}

TEST_CASE("Insurance", "[rules]") {
    const BlackjackRules rules;

    CHECK(rules.canTakeInsurance(card(Rank::Ace), true, false));

    CHECK_FALSE(rules.canTakeInsurance(card(Rank::King), true, false));
    CHECK_FALSE(rules.canTakeInsurance(card(Rank::Ace), false, false));
    CHECK_FALSE(rules.canTakeInsurance(card(Rank::Ace), true, true));

    BlackjackConfig off;
    off.allowInsurance = false;
    CHECK_FALSE(BlackjackRules(off).canTakeInsurance(card(Rank::Ace), true, false));
}

TEST_CASE("Surrender", "[rules]") {
    const Hand sixteen = handOf({ Rank::Ten, Rank::Six });

    BlackjackConfig late;
    late.surrender = SurrenderType::Late;

    BlackjackConfig early;
    early.surrender = SurrenderType::Early;

    BlackjackConfig none;
    none.surrender = SurrenderType::None;

    SECTION("late surrender is only offered after the dealer has peeked") {
        const BlackjackRules rules(late);

        CHECK(rules.canSurrender(sixteen, fresh(), true, false));
        CHECK_FALSE(rules.canSurrender(sixteen, fresh(), false, false));
    }

    SECTION("early surrender is only offered before the dealer peeks") {
        const BlackjackRules rules(early);

        CHECK(rules.canSurrender(sixteen, fresh(), false, false));
        CHECK_FALSE(rules.canSurrender(sixteen, fresh(), true, false));
    }

    SECTION("never when disabled") {
        CHECK_FALSE(BlackjackRules(none).canSurrender(sixteen, fresh(), true, false));
        CHECK_FALSE(BlackjackRules(none).canSurrender(sixteen, fresh(), false, false));
    }

    SECTION("only as the first decision on the original hand") {
        const BlackjackRules rules(late);

        CHECK_FALSE(rules.canSurrender(sixteen, afterActing(), true, false));
        CHECK_FALSE(rules.canSurrender(sixteen, afterSplit(), true, false));
        CHECK_FALSE(rules.canSurrender(handOf({ Rank::Two, Rank::Four, Rank::Ten }), fresh(), true, false));
    }

    SECTION("not against a dealer blackjack") {
        CHECK_FALSE(BlackjackRules(late).canSurrender(sixteen, fresh(), true, true));
    }
}

TEST_CASE("Comparing hands", "[rules]") {
    const BlackjackRules rules;

    const Hand blackjack = handOf({ Rank::Ace, Rank::King });
    const Hand threeCard21 = handOf({ Rank::Seven, Rank::Seven, Rank::Seven });
    const Hand twenty = handOf({ Rank::King, Rank::Queen });
    const Hand nineteen = handOf({ Rank::Ten, Rank::Nine });
    const Hand bust = handOf({ Rank::Ten, Rank::Six, Rank::King });

    SECTION("blackjacks tie") {
        CHECK(rules.compareHands(blackjack, blackjack, fresh()) == HandOutcome::Push);
    }

    SECTION("a dealer blackjack beats any other 21") {
        CHECK(rules.compareHands(threeCard21, blackjack, fresh()) == HandOutcome::DealerBlackjack);
        CHECK(rules.compareHands(twenty, blackjack, fresh()) == HandOutcome::DealerBlackjack);
    }

    SECTION("a player blackjack beats a three-card 21") {
        CHECK(rules.compareHands(blackjack, threeCard21, fresh()) == HandOutcome::PlayerBlackjack);
    }

    SECTION("21 on a split hand is not a blackjack") {
        CHECK(rules.compareHands(blackjack, twenty, afterSplit()) == HandOutcome::PlayerWin);
    }

    SECTION("a split-hand 21 loses to a dealer blackjack") {
        CHECK(rules.compareHands(blackjack, blackjack, afterSplit()) == HandOutcome::DealerBlackjack);
    }

    SECTION("the player busts first, even if the dealer busts too") {
        CHECK(rules.compareHands(bust, bust, fresh()) == HandOutcome::PlayerBust);
        CHECK(rules.compareHands(bust, nineteen, fresh()) == HandOutcome::PlayerBust);
    }

    SECTION("the dealer busting makes the player win") {
        CHECK(rules.compareHands(nineteen, bust, fresh()) == HandOutcome::DealerBust);
    }

    SECTION("otherwise the higher total wins") {
        CHECK(rules.compareHands(twenty, nineteen, fresh()) == HandOutcome::PlayerWin);
        CHECK(rules.compareHands(nineteen, twenty, fresh()) == HandOutcome::DealerWin);
        CHECK(rules.compareHands(nineteen, handOf({ Rank::Five, Rank::Four, Rank::King }), fresh()) == HandOutcome::Push);
    }
}

TEST_CASE("Payout settings are exposed", "[rules]") {
    BlackjackConfig config;
    config.blackjackProfitMultiplier = 1.2;
    config.surrenderRefundFraction = 0.25;

    const BlackjackRules rules(config);

    CHECK(rules.blackjackProfitMultiplier() == 1.2);
    CHECK(rules.surrenderRefundFraction() == 0.25);
    CHECK(rules.insuranceProfitMultiplier() == 2.0);
    CHECK(rules.config().maxHands == 3);
}
