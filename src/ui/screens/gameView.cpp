#include "ui/screens/gameView.hpp"

#include "ui/logic/layout.hpp"
#include "ui/logic/roundText.hpp"
#include "ui/widgets/text.hpp"
#include "ui/widgets/theme.hpp"

#include <string>

namespace ui {

namespace {

constexpr int MARGIN = 10;

constexpr int HUD_Y = 6;

constexpr float DEALER_CARDS_Y = 24.0f;
constexpr int DEALER_LABEL_Y = 92;

constexpr int MESSAGE_Y = 114;

constexpr float PLAYER_CARDS_Y = 146.0f;
constexpr int PLAYER_LABEL_Y = 214;
constexpr int PLAYER_DETAIL_Y = 225;
constexpr int ACTIVE_MARKER_Y = 134;

constexpr float CARD_WIDTH = static_cast<float>(graphics::CardRenderer::CARD_WIDTH);
constexpr float CARD_SPACING = 54.0f;
constexpr float ROW_PADDING = 16.0f;

Color toneColor(ResultTone tone) {
    switch (tone) {
        case ResultTone::Win:  return theme::Win;
        case ResultTone::Lose: return theme::Lose;
        case ResultTone::Neutral: break;
    }

    return theme::Text;
}

void drawDownArrow(int centerX, int topY, Color color) {
    for (int row = 0; row < 4; row++) {
        const int halfWidth = 3 - row;
        DrawRectangle(centerX - halfWidth, topY + row, halfWidth * 2 + 1, 1, color);
    }
}

}  // namespace

GameView::GameView(const graphics::CardRenderer& cards, const DealPacer& pacer)
    : cards_(cards),
      pacer_(pacer) {}

void GameView::draw(const core::Game& game) const {
    drawHud(game);
    drawDealer(game);

    for (std::size_t i = 0; i < game.playerHands().size(); i++)
        drawPlayerHand(game, i);

    drawCenterMessage(game);
}

void GameView::drawHud(const core::Game& game) const {
    int balance = game.bankroll().balance();
    int bet = game.bankroll().wager();

    if (game.phase() == core::RoundPhase::RoundOver && pacer_.isBusy(game)) {
        balance -= game.roundPayout();
        bet = game.roundPayout() - game.roundNet();
    }

    drawText("BALANCE " + std::to_string(balance), MARGIN, HUD_Y, TextSize::Small, theme::TextDim);

    if (bet > 0) {
        drawTextRight("BET " + std::to_string(bet),
            CANVAS_WIDTH - MARGIN, HUD_Y, TextSize::Small, theme::Gold);
    }
}

void GameView::drawDealer(const core::Game& game) const {
    const core::Hand dealer = pacer_.visibleHand(game.dealerHand());
    if (dealer.size() == 0)
        return;

    const bool holeCardUp = pacer_.holeCardFaceUp(game);
    drawCardRow(
        dealer.cards(),
        CANVAS_CENTER_X,
        DEALER_CARDS_Y,
        CANVAS_WIDTH - 2.0f * MARGIN,
        !holeCardUp,
        game.deckBackVariant()
    );

    std::string label = "DEALER";
    Color color = theme::TextDim;

    if (holeCardUp) {
        label += " " + std::to_string(dealer.value());
        color = dealer.isBust() ? theme::Lose : theme::Text;
    }

    drawTextCentered(label, static_cast<int>(CANVAS_CENTER_X), DEALER_LABEL_Y, TextSize::Small, color);
}

void GameView::drawPlayerHand(const core::Game& game, std::size_t index) const {
    const auto& hands = game.playerHands();
    const core::PlayerHand& player = hands[index];

    const core::Hand shown = pacer_.visibleHand(player.hand);
    const bool settled = !pacer_.isBusy(game);

    const bool split = hands.size() > 1;
    const bool active = split
        && settled
        && game.phase() == core::RoundPhase::PlayerTurn
        && game.activeHandIndex() == index;

    const float slotWidth = CANVAS_WIDTH / static_cast<float>(hands.size());
    const float centerX = slotCenterX(index, hands.size(), CANVAS_WIDTH);
    const int centerXi = static_cast<int>(centerX);

    drawCardRow(shown.cards(), centerX, PLAYER_CARDS_Y, slotWidth - ROW_PADDING, false, 0);

    Color totalColor = theme::Text;
    if (shown.isBust())
        totalColor = theme::Lose;
    else if (active)
        totalColor = theme::Gold;

    drawTextCentered(std::to_string(shown.value()), centerXi, PLAYER_LABEL_Y, TextSize::Small, totalColor);

    if (active)
        drawDownArrow(centerXi, ACTIVE_MARKER_Y, theme::Gold);

    if (!split)
        return;

    if (player.outcome && settled) {
        const ResultText result = handResult(player);

        drawTextCentered(result.text, centerXi, PLAYER_DETAIL_Y, TextSize::Small, toneColor(result.tone));
    } else if (player.state.doubledDown && !player.outcome) {
        drawTextCentered("DOUBLED", centerXi, PLAYER_DETAIL_Y, TextSize::Small, theme::TextDim);
    }
}

void GameView::drawCenterMessage(const core::Game& game) const {
    if (pacer_.isBusy(game))
        return;

    const int centerX = static_cast<int>(CANVAS_CENTER_X);
    switch (game.phase()) {
        case core::RoundPhase::RoundOver: {
            const ResultText result = roundResult(game.playerHands(), game.roundNet(), game.insuranceNet() > 0);

            drawTextCentered(result.text, centerX, MESSAGE_Y, TextSize::Large, toneColor(result.tone));
            break;
        }

        case core::RoundPhase::Insurance:
            drawTextCentered("INSURANCE PAYS 2 TO 1", centerX, MESSAGE_Y + 5, TextSize::Small, theme::TextDim);
            break;

        case core::RoundPhase::Ready:
            if (game.isOutOfChips())
                drawTextCentered("OUT OF CREDITS", centerX, MESSAGE_Y + 5, TextSize::Small, theme::Lose);
            else
                drawTextCentered("PLACE YOUR BET", centerX, MESSAGE_Y + 5, TextSize::Small, theme::TextDim);
            break;

        case core::RoundPhase::PlayerTurn:
        case core::RoundPhase::DealerTurn:
            break;
    }
}

void GameView::drawCardRow(
    const std::vector<core::Card>& cards,
    float centerX,
    float y,
    float availableWidth,
    bool hideSecondCard,
    int backVariant
) const {
    if (cards.empty())
        return;

    const RowLayout row = layoutCardRow(cards.size(), centerX, availableWidth, CARD_WIDTH, CARD_SPACING);

    for (std::size_t i = 0; i < cards.size(); i++) {
        const float x = row.startX + static_cast<float>(i) * row.spacing;

        if (hideSecondCard && i == 1)
            cards_.drawBack(x, y, 1.0f, backVariant);
        else
            cards_.draw(cards[i], x, y);
    }
}

}  // namespace ui
