#include "helpers.hpp"

#include "ui/logic/roundText.hpp"

#include <algorithm>
#include <random>

using test::betAndDeal;
using test::gameWith;

TEST_CASE("Betting", "[game][betting]") {
    Game game = gameWith({});

    SECTION("a new game is ready for a bet") {
        CHECK(game.phase() == RoundPhase::Ready);
        CHECK(game.isBettingPhase());
        CHECK(game.bankroll().balance() == 500);
        CHECK(game.playerHands().empty());
    }

    SECTION("a round needs at least the minimum bet") {
        CHECK_FALSE(game.canStartRound());
        CHECK_FALSE(game.startRound());

        REQUIRE(game.addToWager(Game::MINIMUM_BET - 1));
        CHECK_FALSE(game.canStartRound());

        REQUIRE(game.addToWager(1));
        CHECK(game.canStartRound());
    }

    SECTION("chips can be added and cleared") {
        REQUIRE(game.addToWager(50));
        REQUIRE(game.addToWager(20));

        CHECK(game.bankroll().wager() == 70);
        CHECK(game.bankroll().balance() == 430);

        REQUIRE(game.clearWager());

        CHECK(game.bankroll().wager() == 0);
        CHECK(game.bankroll().balance() == 500);
    }

    SECTION("you can't bet more than your balance") {
        CHECK_FALSE(game.addToWager(501));
    }
}

TEST_CASE("The opening deal", "[game]") {
    Game game = gameWith({ Rank::Ten, Rank::Nine, Rank::Seven, Rank::Eight });
    betAndDeal(game, 50);

    REQUIRE(game.playerHands().size() == 1);

    const Hand& player = game.playerHands().front().hand;
    const Hand& dealer = game.dealerHand();

    SECTION("cards go out alternately, player first") {
        CHECK(player.cards()[0].rank == Rank::Ten);
        CHECK(player.cards()[1].rank == Rank::Seven);
        CHECK(dealer.cards()[0].rank == Rank::Nine);
        CHECK(dealer.cards()[1].rank == Rank::Eight);
    }

    SECTION("the player acts next and the dealer's hole card is hidden") {
        CHECK(game.phase() == RoundPhase::PlayerTurn);
        CHECK(game.dealerHoleCardHidden());
        CHECK_FALSE(game.isBettingPhase());
    }

    SECTION("the bet is locked in") {
        CHECK(game.playerHands().front().wager == 50);
        CHECK(game.bankroll().wager() == 50);
    }

    SECTION("no betting while a round is in play") {
        CHECK_FALSE(game.addToWager(10));
        CHECK_FALSE(game.clearWager());
        CHECK_FALSE(game.startRound());
    }
}

TEST_CASE("Actions are refused outside the player's turn", "[game]") {
    Game game = gameWith({ Rank::Ten, Rank::Nine, Rank::Seven, Rank::Eight });

    CHECK_FALSE(game.canHit());
    CHECK_FALSE(game.canStand());
    CHECK_FALSE(game.canDoubleDown());
    CHECK_FALSE(game.canSplit());
    CHECK_FALSE(game.canSurrender());

    CHECK_FALSE(game.hit());
    CHECK_FALSE(game.stand());
    CHECK_FALSE(game.doubleDown());
    CHECK_FALSE(game.split());
    CHECK_FALSE(game.surrender());
}

TEST_CASE("Natural blackjack", "[game][blackjack]") {
    SECTION("pays 3 to 2") {
        Game game = gameWith({ Rank::Ace, Rank::Nine, Rank::King, Rank::Seven });
        betAndDeal(game, 100);

        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(*game.playerHands().front().outcome == HandOutcome::PlayerBlackjack);
        CHECK(game.bankroll().balance() == 650);
        CHECK(game.roundNet() == 150);
        CHECK_FALSE(game.dealerHoleCardHidden());
    }

    SECTION("against a dealer blackjack is a push") {
        Game game = gameWith({ Rank::Ace, Rank::Ace, Rank::King, Rank::King });
        betAndDeal(game, 100);
        REQUIRE(game.declineInsurance());  // dealer shows an ace

        CHECK(*game.playerHands().front().outcome == HandOutcome::Push);
        CHECK(game.bankroll().balance() == 500);
        CHECK(game.roundNet() == 0);
    }

    SECTION("a dealer blackjack ends the round before the player can act") {
        Game game = gameWith({ Rank::Ten, Rank::Ace, Rank::Nine, Rank::King });
        betAndDeal(game, 100);
        REQUIRE(game.declineInsurance());  // dealer shows an ace

        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(*game.playerHands().front().outcome == HandOutcome::DealerBlackjack);
        CHECK(game.bankroll().balance() == 400);
        CHECK(game.roundNet() == -100);
        CHECK_FALSE(game.canHit());
    }
}

TEST_CASE("Hit and stand", "[game]") {
    SECTION("busting loses immediately and the dealer doesn't draw") {
        Game game = gameWith({ Rank::Ten, Rank::Nine, Rank::Six, Rank::Eight, Rank::King });
        betAndDeal(game, 100);

        REQUIRE(game.hit());

        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(*game.playerHands().front().outcome == HandOutcome::PlayerBust);
        CHECK(game.dealerHand().size() == 2);
        CHECK(game.bankroll().balance() == 400);
        CHECK(game.roundNet() == -100);
    }

    SECTION("a hit that doesn't bust lets the player continue") {
        Game game = gameWith({ Rank::Ten, Rank::Nine, Rank::Two, Rank::Eight, Rank::Three });
        betAndDeal(game, 50);

        REQUIRE(game.hit());

        CHECK(game.phase() == RoundPhase::PlayerTurn);
        CHECK(game.playerHands().front().hand.value() == 15);
        CHECK(game.canHit());
    }

    SECTION("hitting to exactly 21 ends the turn") {
        Game game = gameWith({ Rank::Ten, Rank::Ten, Rank::Five, Rank::Seven, Rank::Six });
        betAndDeal(game, 50);

        REQUIRE(game.hit());

        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(*game.playerHands().front().outcome == HandOutcome::PlayerWin);
    }

    SECTION("standing makes the dealer draw to 17 and the higher hand wins") {
        Game game = gameWith({ Rank::Ten, Rank::Ten, Rank::Nine, Rank::Six, Rank::Two });
        betAndDeal(game, 100);

        REQUIRE(game.stand());

        CHECK(game.dealerHand().size() == 3);
        CHECK(game.dealerHand().value() == 18);
        CHECK(*game.playerHands().front().outcome == HandOutcome::PlayerWin);
        CHECK(game.bankroll().balance() == 600);
        CHECK(game.roundNet() == 100);
        CHECK(game.roundPayout() == 200);
    }

    SECTION("the dealer busting pays the player") {
        Game game = gameWith({ Rank::Ten, Rank::Ten, Rank::Eight, Rank::Six, Rank::King });
        betAndDeal(game, 100);

        REQUIRE(game.stand());

        CHECK(*game.playerHands().front().outcome == HandOutcome::DealerBust);
        CHECK(game.bankroll().balance() == 600);
    }

    SECTION("equal totals push and the bet comes back") {
        Game game = gameWith({ Rank::Ten, Rank::Ten, Rank::Eight, Rank::Eight });
        betAndDeal(game, 100);

        REQUIRE(game.stand());

        CHECK(*game.playerHands().front().outcome == HandOutcome::Push);
        CHECK(game.bankroll().balance() == 500);
        CHECK(game.roundNet() == 0);
    }

    SECTION("the dealer wins with the higher total") {
        Game game = gameWith({ Rank::Ten, Rank::Ten, Rank::Seven, Rank::Nine });
        betAndDeal(game, 100);

        REQUIRE(game.stand());

        CHECK(*game.playerHands().front().outcome == HandOutcome::DealerWin);
        CHECK(game.bankroll().balance() == 400);
    }

    SECTION("once the round is over the player can't act any more") {
        Game game = gameWith({ Rank::Ten, Rank::Ten, Rank::Seven, Rank::Nine });
        betAndDeal(game, 100);
        REQUIRE(game.stand());

        CHECK_FALSE(game.hit());
        CHECK_FALSE(game.stand());
    }
}

TEST_CASE("Doubling down", "[game][double]") {
    SECTION("doubles the wager, draws exactly one card and ends the turn") {
        Game game = gameWith({ Rank::Five, Rank::Ten, Rank::Six, Rank::Seven, Rank::Ten });
        betAndDeal(game, 50);

        REQUIRE(game.canDoubleDown());
        REQUIRE(game.doubleDown());

        const PlayerHand& hand = game.playerHands().front();

        CHECK(hand.wager == 100);
        CHECK(hand.hand.size() == 3);
        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(*hand.outcome == HandOutcome::PlayerWin);
        CHECK(game.bankroll().balance() == 600);
        CHECK(game.roundNet() == 100);
    }

    SECTION("a lost double costs both bets") {
        Game game = gameWith({ Rank::Five, Rank::Ten, Rank::Six, Rank::Seven, Rank::Two });
        betAndDeal(game, 50);

        REQUIRE(game.doubleDown());

        CHECK(game.bankroll().balance() == 400);
        CHECK(game.roundNet() == -100);
    }

    SECTION("needs enough credits to match the bet") {
        Game game = gameWith({ Rank::Five, Rank::Ten, Rank::Six, Rank::Seven, Rank::Ten }, test::tableConfig(), 100);
        betAndDeal(game, 100);

        CHECK_FALSE(game.canDoubleDown());
        CHECK_FALSE(game.doubleDown());
        CHECK(game.playerHands().front().wager == 100);
    }

    SECTION("is only possible before hitting") {
        Game game = gameWith({ Rank::Two, Rank::Ten, Rank::Three, Rank::Seven, Rank::Two });
        betAndDeal(game, 50);

        REQUIRE(game.canDoubleDown());
        REQUIRE(game.hit());

        CHECK_FALSE(game.canDoubleDown());
    }
}

TEST_CASE("Splitting", "[game][split]") {
    SECTION("creates two hands, each with its own full bet and a new card") {
        Game game = gameWith({
            Rank::Eight, Rank::Ten, Rank::Eight, Rank::Seven, 
            Rank::Three, Rank::King
        });
        betAndDeal(game, 50);

        REQUIRE(game.canSplit());
        REQUIRE(game.split());

        REQUIRE(game.playerHands().size() == 2);

        const PlayerHand& first = game.playerHands()[0];
        const PlayerHand& second = game.playerHands()[1];

        CHECK(first.hand.value() == 11);
        CHECK(second.hand.value() == 18);
        CHECK(first.wager == 50);
        CHECK(second.wager == 50);
        CHECK(game.bankroll().balance() == 400);
        CHECK(game.bankroll().wager() == 100);

        CHECK(game.phase() == RoundPhase::PlayerTurn);
        CHECK(game.activeHandIndex() == 0);
    }

    SECTION("hands are played left to right, then the dealer plays") {
        Game game = gameWith({
            Rank::Eight, Rank::Ten, Rank::Eight, Rank::Seven,
            Rank::Three, Rank::King,
            Rank::Ten                                           // first hand hits: 8+3+10 = 21
        });
        betAndDeal(game, 50);
        REQUIRE(game.split());

        REQUIRE(game.hit());  // 21 finishes the first hand automatically

        CHECK(game.phase() == RoundPhase::PlayerTurn);
        CHECK(game.activeHandIndex() == 1);

        REQUIRE(game.stand());  // 18 vs dealer 17

        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(*game.playerHands()[0].outcome == HandOutcome::PlayerWin);
        CHECK(*game.playerHands()[1].outcome == HandOutcome::PlayerWin);
        CHECK(game.bankroll().balance() == 600);
        CHECK(game.roundNet() == 100);
    }

    SECTION("hands are settled independently") {
        Game game = gameWith({
            Rank::Eight, Rank::Ten, Rank::Eight, Rank::Seven,
            Rank::Two, Rank::King
        });
        betAndDeal(game, 50);
        REQUIRE(game.split());

        REQUIRE(game.stand());  // first hand stays on 10
        REQUIRE(game.stand());  // second hand stands on 18

        CHECK(*game.playerHands()[0].outcome == HandOutcome::DealerWin);
        CHECK(*game.playerHands()[1].outcome == HandOutcome::PlayerWin);

        CHECK(game.playerHands()[0].net() == -50);
        CHECK(game.playerHands()[1].net() == 50);
        CHECK(game.roundNet() == 0);
        CHECK(game.bankroll().balance() == 500);
    }

    SECTION("not possible without a pair, or without the credits for a second bet") {
        Game noPair = gameWith({ Rank::Ten, Rank::Nine, Rank::Eight, Rank::Seven });
        betAndDeal(noPair, 50);
        CHECK_FALSE(noPair.canSplit());
        CHECK_FALSE(noPair.split());

        Game broke = gameWith({ Rank::Eight, Rank::Ten, Rank::Eight, Rank::Seven }, test::tableConfig(), 100);
        betAndDeal(broke, 100);
        CHECK_FALSE(broke.canSplit());
    }

    SECTION("re-splitting is limited to the maximum number of hands") {
        BlackjackConfig config = test::tableConfig();
        config.allowResplitting = true;
        config.maxHands = 3;

        Game game = gameWith({
            Rank::Eight, Rank::Ten, Rank::Eight, Rank::Seven,
            Rank::Eight, Rank::Five,                            // first split: 8+8 and 8+5
            Rank::Three, Rank::Two                              // second split of the first hand
        }, config);
        betAndDeal(game, 50);

        REQUIRE(game.split());
        REQUIRE(game.canSplit());
        REQUIRE(game.split());

        CHECK(game.playerHands().size() == 3);
        CHECK(game.bankroll().wager() == 150);
        CHECK_FALSE(game.canSplit());
    }
}

TEST_CASE("Surrender", "[game][surrender]") {
    SECTION("late surrender returns half the bet") {
        Game game = gameWith({ Rank::Ten, Rank::Ten, Rank::Six, Rank::Seven });
        betAndDeal(game, 100);

        REQUIRE(game.canSurrender());
        REQUIRE(game.surrender());

        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(*game.playerHands().front().outcome == HandOutcome::Surrender);
        CHECK(game.bankroll().balance() == 450);
        CHECK(game.roundNet() == -50);
    }

    SECTION("isn't available after hitting") {
        Game game = gameWith({ Rank::Two, Rank::Ten, Rank::Three, Rank::Seven, Rank::Four });
        betAndDeal(game, 100);

        REQUIRE(game.canSurrender());
        REQUIRE(game.hit());

        CHECK_FALSE(game.canSurrender());
    }

    SECTION("isn't available on a split hand") {
        Game game = gameWith({
            Rank::Eight, Rank::Ten, Rank::Eight, Rank::Seven,
            Rank::Two, Rank::Three
        });
        betAndDeal(game, 50);
        REQUIRE(game.split());

        CHECK_FALSE(game.canSurrender());
    }

    SECTION("the refund follows the configured fraction") {
        BlackjackConfig config = test::tableConfig();
        config.surrenderRefundFraction = 0.25;

        Game game = gameWith({ Rank::Ten, Rank::Ten, Rank::Six, Rank::Seven }, config);
        betAndDeal(game, 100);

        REQUIRE(game.surrender());

        CHECK(game.bankroll().balance() == 425);
    }

    SECTION("with early surrender the dealer hasn't peeked yet") {
        BlackjackConfig config = test::tableConfig();
        config.surrender = SurrenderType::Early;

        // Dealer is hiding a blackjack.
        const std::initializer_list<Rank> deck = { Rank::Ten, Rank::Ace, Rank::Six, Rank::King };

        SECTION("so the player can still surrender against it") {
            Game game = gameWith(deck, config);
            betAndDeal(game, 100);
            REQUIRE(game.declineInsurance());

            REQUIRE(game.phase() == RoundPhase::PlayerTurn);
            REQUIRE(game.surrender());

            CHECK(game.bankroll().balance() == 450);
        }

        SECTION("and any other action reveals the blackjack") {
            Game game = gameWith(deck, config);
            betAndDeal(game, 100);
            REQUIRE(game.declineInsurance());

            REQUIRE(game.hit());

            CHECK(game.phase() == RoundPhase::RoundOver);
            CHECK(*game.playerHands().front().outcome == HandOutcome::DealerBlackjack);
            CHECK(game.playerHands().front().hand.size() == 2);
            CHECK(game.bankroll().balance() == 400);
        }
    }
}

TEST_CASE("Insurance", "[game][insurance]") {
    SECTION("is offered when the dealer shows an ace, before anything else happens") {
        Game game = gameWith({ Rank::Ten, Rank::Ace, Rank::Nine, Rank::Six });
        betAndDeal(game, 100);

        CHECK(game.phase() == RoundPhase::Insurance);
        CHECK(game.canTakeInsurance());
        CHECK(game.insuranceCost() == 50);
        CHECK(game.dealerHoleCardHidden());

        CHECK_FALSE(game.canHit());
        CHECK_FALSE(game.canStand());
        CHECK_FALSE(game.hit());
    }

    SECTION("is not offered for any other up card") {
        Game game = gameWith({ Rank::Ten, Rank::King, Rank::Nine, Rank::Five });
        betAndDeal(game, 100);

        CHECK(game.phase() == RoundPhase::PlayerTurn);
        CHECK_FALSE(game.canTakeInsurance());
        CHECK_FALSE(game.takeInsurance());
        CHECK_FALSE(game.declineInsurance());
    }

    SECTION("is not offered if the player can't afford it") {
        Game game = gameWith({ Rank::Ten, Rank::Ace, Rank::Nine, Rank::Six }, test::tableConfig(), 100);
        betAndDeal(game, 100);

        CHECK(game.phase() == RoundPhase::PlayerTurn);
    }

    SECTION("can be turned off by the table rules") {
        BlackjackConfig config = test::tableConfig();
        config.allowInsurance = false;

        Game game = gameWith({ Rank::Ten, Rank::Ace, Rank::Nine, Rank::Six }, config);
        betAndDeal(game, 100);

        CHECK(game.phase() == RoundPhase::PlayerTurn);
    }

    SECTION("declining against a dealer blackjack loses the hand") {
        Game game = gameWith({ Rank::Ten, Rank::Ace, Rank::Nine, Rank::King });
        betAndDeal(game, 100);

        REQUIRE(game.declineInsurance());

        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(game.roundNet() == -100);
        CHECK(game.insuranceBet() == 0);
    }

    SECTION("declining when the dealer has no blackjack carries on as normal") {
        Game game = gameWith({ Rank::Ten, Rank::Ace, Rank::Nine, Rank::Six });
        betAndDeal(game, 100);

        REQUIRE(game.declineInsurance());

        CHECK(game.phase() == RoundPhase::PlayerTurn);
        CHECK(game.canHit());
    }

    SECTION("taking it against a dealer blackjack pays 2 to 1 and cancels out the lost hand") {
        Game game = gameWith({ Rank::Ten, Rank::Ace, Rank::Nine, Rank::King });
        betAndDeal(game, 100);

        REQUIRE(game.takeInsurance());

        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(game.insuranceBet() == 50);
        CHECK(game.insuranceNet() == 100);
        CHECK(game.playerHands().front().net() == -100);
        CHECK(game.roundNet() == 0);
        CHECK(game.bankroll().balance() == 500);
    }

    SECTION("taking it when the dealer has no blackjack loses the insurance bet") {
        Game game = gameWith({ Rank::Ten, Rank::Ace, Rank::Nine, Rank::Six });
        betAndDeal(game, 100);

        REQUIRE(game.takeInsurance());

        CHECK(game.phase() == RoundPhase::PlayerTurn);
        CHECK(game.bankroll().balance() == 350);  // 500 - 100 bet - 50 insurance

        REQUIRE(game.stand());

        CHECK(game.insuranceNet() == -50);
        CHECK(game.roundNet() == 50);
        CHECK(game.bankroll().balance() == 550);
    }

    SECTION("insurance on a player blackjack is 'even money'") {
        Game game = gameWith({ Rank::Ace, Rank::Ace, Rank::King, Rank::King });
        betAndDeal(game, 100);

        REQUIRE(game.takeInsurance());

        CHECK(game.phase() == RoundPhase::RoundOver);
        CHECK(game.roundNet() == 100);
        CHECK(game.bankroll().balance() == 600);
    }

    SECTION("insurance can't be taken twice or outside its phase") {
        Game game = gameWith({ Rank::Ten, Rank::Ace, Rank::Nine, Rank::Six });
        betAndDeal(game, 100);

        REQUIRE(game.takeInsurance());

        CHECK_FALSE(game.takeInsurance());
        CHECK_FALSE(game.declineInsurance());
        CHECK(game.insuranceBet() == 50);
    }

    SECTION("a new round starts without the old insurance bet") {
        Game game = gameWith({
            Rank::Ten, Rank::Ace, Rank::Nine, Rank::King,
            Rank::Ten, Rank::Nine, Rank::Eight, Rank::Seven
        });
        betAndDeal(game, 100);
        REQUIRE(game.takeInsurance());

        betAndDeal(game, 50);

        CHECK(game.insuranceBet() == 0);
        CHECK(game.insuranceNet() == 0);
    }
}

TEST_CASE("Running out of credits", "[game][rebuy]") {
    Game game = gameWith({ Rank::Ten, Rank::Nine, Rank::Six, Rank::Eight, Rank::King }, test::tableConfig(), 100);
    betAndDeal(game, 100);
    REQUIRE(game.hit());

    REQUIRE(game.phase() == RoundPhase::RoundOver);

    SECTION("is detected once the round is over") {
        CHECK(game.bankroll().balance() == 0);
        CHECK(game.isOutOfChips());
        CHECK_FALSE(game.addToWager(10));
    }

    SECTION("a rebuy tops the balance back up to the starting credits") {
        CHECK(game.rebuyAmount() == 100);
        REQUIRE(game.rebuy());

        CHECK(game.bankroll().balance() == 100);
        CHECK_FALSE(game.isOutOfChips());
        CHECK(game.addToWager(10));
    }

    SECTION("a second rebuy isn't possible") {
        REQUIRE(game.rebuy());

        CHECK_FALSE(game.rebuy());
    }
}

TEST_CASE("A rebuy isn't offered to someone who still has chips", "[game][rebuy]") {
    Game game = gameWith({});

    CHECK_FALSE(game.isOutOfChips());
    CHECK_FALSE(game.rebuy());
}

TEST_CASE("Starting a new round clears the table", "[game]") {
    Game game = gameWith({
        Rank::Ten, Rank::Ten, Rank::Seven, Rank::Nine,
        Rank::Ten, Rank::Nine, Rank::Eight, Rank::Seven
    });

    betAndDeal(game, 50);
    REQUIRE(game.stand());
    REQUIRE(game.phase() == RoundPhase::RoundOver);

    REQUIRE(game.addToWager(20));
    CHECK(game.playerHands().size() == 1);

    REQUIRE(game.startRound());

    CHECK(game.phase() == RoundPhase::PlayerTurn);
    CHECK(game.playerHands().size() == 1);
    CHECK(game.playerHands().front().hand.size() == 2);
    CHECK(game.playerHands().front().wager == 20);
    CHECK_FALSE(game.playerHands().front().outcome.has_value());
    CHECK(game.dealerHand().size() == 2);
    CHECK(game.roundNet() == 0);
}

TEST_CASE("Cards are numbered 1, 2, 3... in the order they are dealt", "[game][dealOrder]") {
    Game game = gameWith({ Rank::Ten, Rank::Nine, Rank::Seven, Rank::Eight, Rank::Two });

    CHECK(game.lastDealOrder() == 0);

    betAndDeal(game, 50);

    const Hand& player = game.playerHands().front().hand;
    const Hand& dealer = game.dealerHand();

    REQUIRE(player.size() == 2);
    REQUIRE(dealer.size() == 2);

    // Player, dealer, player, dealer.
    CHECK(player.cards()[0].dealOrder == 1);
    CHECK(dealer.cards()[0].dealOrder == 2);
    CHECK(player.cards()[1].dealOrder == 3);
    CHECK(dealer.cards()[1].dealOrder == 4);
    CHECK(game.lastDealOrder() == 4);

    REQUIRE(game.hit());
    CHECK(game.playerHands().front().hand.cards().back().dealOrder == 5);
    CHECK(game.lastDealOrder() == 5);
}

TEST_CASE("The deck is reshuffled when it runs low", "[game][deck]") {
    SECTION("before a round, if fewer cards than the threshold remain") {
        BlackjackConfig config;
        Game game(config, 500, Deck::stacked({ test::card(Rank::Two), test::card(Rank::Three) }));

        betAndDeal(game, 10);

        CHECK(game.deckRemaining() == 52 - 4);
    }

    SECTION("but not when there are enough cards") {
        BlackjackConfig config = test::tableConfig();
        Game game = gameWith({
            Rank::Ten, Rank::Nine, Rank::Seven, Rank::Eight, Rank::Two, Rank::Three
        }, config);

        betAndDeal(game, 10);

        CHECK(game.deckRemaining() == 2);
    }
}

TEST_CASE("Running out of cards mid-round doesn't crash", "[game][deck]") {
    Game game = gameWith({ Rank::Ten, Rank::Two, Rank::Nine, Rank::Three });
    betAndDeal(game, 10);

    CHECK_NOTHROW(game.stand());
    CHECK(game.phase() == RoundPhase::RoundOver);
}

TEST_CASE("The round result text matches what the game paid out", "[game][roundText]") {
    Game game = gameWith({ Rank::Ace, Rank::Nine, Rank::King, Rank::Seven });
    betAndDeal(game, 100);

    const ui::ResultText result = ui::roundResult(game.playerHands(), game.roundNet());

    CHECK(result.text == "BLACKJACK +150");
    CHECK(result.tone == ui::ResultTone::Win);
}

TEST_CASE("Random play never creates or destroys credits", "[game][fuzz]") {
    BlackjackConfig standard = test::tableConfig();
    standard.reshuffleBelow = 20;

    BlackjackConfig generous = standard;
    generous.allowDoubleAfterSplit = true;
    generous.allowResplitting = true;
    generous.maxHands = 4;
    generous.dealerHitsSoft17 = true;

    BlackjackConfig early = standard;
    early.surrender = SurrenderType::Early;

    int configIndex = 0;

    for (const BlackjackConfig& config : { standard, generous, early }) {
        DYNAMIC_SECTION("config " << configIndex++) {
            std::mt19937 choice(12345);
            Game game(config, 500, Deck(777u));

            for (int round = 0; round < 400; ++round) {
                if (game.isOutOfChips())
                    REQUIRE(game.rebuy());

                const int bet = std::min(game.bankroll().balance(), (1 + static_cast<int>(choice() % 5)) * 10);
                REQUIRE(game.addToWager(bet));

                const int creditsInPlay = game.bankroll().totalCredits();

                REQUIRE(game.startRound());

                int actions = 0;
                while (game.phase() == RoundPhase::PlayerTurn || game.phase() == RoundPhase::Insurance) {
                    REQUIRE(++actions < 100);

                    if (game.phase() == RoundPhase::Insurance) {
                        if (choice() % 2 == 0)
                            REQUIRE(game.takeInsurance());
                        else
                            REQUIRE(game.declineInsurance());

                        continue;
                    }

                    switch (choice() % 5) {
                        case 0: game.hit(); break;
                        case 1: game.stand(); break;
                        case 2: game.doubleDown(); break;
                        case 3: game.split(); break;
                        case 4: game.surrender(); break;
                    }

                    REQUIRE(game.bankroll().balance() >= 0);

                    if (game.phase() != RoundPhase::RoundOver)
                        REQUIRE(game.bankroll().totalCredits() == creditsInPlay);
                }

                REQUIRE(game.phase() == RoundPhase::RoundOver);
                REQUIRE(game.bankroll().wager() == 0);

                int hands = 0;
                int net = 0;
                for (const PlayerHand& hand : game.playerHands()) {
                    REQUIRE(hand.outcome.has_value());
                    REQUIRE(hand.payout >= 0);

                    net += hand.net();
                    ++hands;
                }

                REQUIRE(hands <= config.maxHands);
                REQUIRE(net + game.insuranceNet() == game.roundNet());
                REQUIRE(game.bankroll().balance() == creditsInPlay + game.roundNet());
            }
        }
    }
}
