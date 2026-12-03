#include "ui/screens/actionBar.hpp"

#include "ui/logic/focus.hpp"
#include "ui/logic/layout.hpp"
#include "ui/widgets/input.hpp"

#include <string>
#include <vector>

namespace ui {

namespace {

constexpr float BUTTON_Y = 246.0f;
constexpr float BUTTON_WIDTH = 90.0f;
constexpr float BUTTON_HEIGHT = 18.0f;
constexpr float BUTTON_GAP = 4.0f;

constexpr int BUTTONS_PER_ROW = 5;

constexpr float CHIP_SCALE = 0.5f;
constexpr float CHIP_INSET = 11.0f;

constexpr int MENU_FOCUS_ID = 1000;

constexpr float INSURANCE_WIDTH = 120.0f;
constexpr float NO_INSURANCE_WIDTH = 96.0f;

constexpr Rectangle slot(int index) {
    constexpr float ROW_WIDTH = BUTTONS_PER_ROW * BUTTON_WIDTH + (BUTTONS_PER_ROW - 1) * BUTTON_GAP;
    constexpr float START_X = (CANVAS_WIDTH - ROW_WIDTH) / 2.0f;

    return Rectangle{ START_X + static_cast<float>(index) * (BUTTON_WIDTH + BUTTON_GAP), BUTTON_Y, BUTTON_WIDTH, BUTTON_HEIGHT };
}

constexpr Rectangle centeredSlot(float width) {
    return Rectangle{ (CANVAS_WIDTH - width) / 2.0f, BUTTON_Y, width, BUTTON_HEIGHT };
}

constexpr Rectangle insuranceSlot(bool accept) {
    constexpr float PAIR_WIDTH = INSURANCE_WIDTH + BUTTON_GAP + NO_INSURANCE_WIDTH;
    constexpr float START_X = (CANVAS_WIDTH - PAIR_WIDTH) / 2.0f;

    return accept
        ? Rectangle{ START_X, BUTTON_Y, INSURANCE_WIDTH, BUTTON_HEIGHT }
        : Rectangle{ START_X + INSURANCE_WIDTH + BUTTON_GAP, BUTTON_Y, NO_INSURANCE_WIDTH, BUTTON_HEIGHT };
}

constexpr Rectangle MENU_BUTTON_BOUNDS = { (CANVAS_WIDTH - 44.0f) / 2.0f, 4.0f, 44.0f, 14.0f };

constexpr Color Green { 50, 105, 75, 255 };
constexpr Color Red   { 145, 65, 55, 255 };
constexpr Color Blue  { 65, 85, 125, 255 };
constexpr Color Purple{ 120, 85, 145, 255 };
constexpr Color Amber { 145, 100, 45, 255 };
constexpr Color Brown { 100, 75, 55, 255 };
constexpr Color Deal  { 65, 110, 75, 255 };

struct Visibility {
    bool play;
    bool insurance;
    bool rebuy;
    bool betting;
};

Visibility visibilityFor(const core::Game& game) {
    const core::RoundPhase phase = game.phase();

    Visibility v{};
    v.play = phase == core::RoundPhase::PlayerTurn;
    v.insurance = phase == core::RoundPhase::Insurance;
    v.rebuy = !v.play && !v.insurance && game.isOutOfChips();
    v.betting = !v.play && !v.insurance && !v.rebuy && game.isBettingPhase();

    return v;
}

}  // namespace

ActionBar::ActionBar(const graphics::ChipRenderer& chips)
    : chips_(chips),
      entries_{{
          { Action::Hit,              Button(slot(0), "HIT",       Green),  std::nullopt },
          { Action::Stand,            Button(slot(1), "STAND",     Red),    std::nullopt },
          { Action::DoubleDown,       Button(slot(2), "DOUBLE",    Blue),   std::nullopt },
          { Action::Split,            Button(slot(3), "SPLIT",     Purple), std::nullopt },
          { Action::Surrender,        Button(slot(4), "SURRENDER", Amber),  std::nullopt },

          { Action::TakeInsurance,    Button(insuranceSlot(true),  "INSURANCE", Blue),  std::nullopt },
          { Action::DeclineInsurance, Button(insuranceSlot(false), "NO THANKS", Brown), std::nullopt },

          { Action::Chip10,           Button(slot(0), "+10",   Color{ 120, 45, 50, 255 }), graphics::ChipColor::Red },
          { Action::Chip20,           Button(slot(1), "+20",   Color{ 45, 75, 120, 255 }), graphics::ChipColor::Blue },
          { Action::Chip50,           Button(slot(2), "+50",   Color{ 45, 95, 55, 255 }),  graphics::ChipColor::Green },
          { Action::ClearBet,         Button(slot(3), "CLEAR", Brown),                     std::nullopt },
          { Action::Deal,             Button(slot(4), "DEAL",  Deal),                      std::nullopt },

          { Action::Rebuy,            Button(centeredSlot(130.0f), "REBUY", Deal),         std::nullopt },
      }},
      menuButton_(MENU_BUTTON_BOUNDS, "KEYS", Color{ 40, 80, 62, 255 }) {}

ActionBar::Entry& ActionBar::entry(Action action) {
    return entries_[index(action)];
}

const ActionBar::Entry& ActionBar::entry(Action action) const {
    return entries_[index(action)];
}

bool ActionBar::isUsable(const Entry& e) {
    return e.visible && e.button.isEnabled();
}

void ActionBar::refresh(const core::Game& game, bool locked, const Keybindings& keys) {
    const Visibility show = visibilityFor(game);

    const int balance = game.bankroll().balance();
    const bool canBet = game.isBettingPhase() && !game.isOutOfChips();

    for (Entry& e : entries_) {
        bool visible = false;
        bool allowed = false;

        switch (e.action) {
            case Action::Hit:               visible = show.play; allowed = game.canHit(); break;
            case Action::Stand:             visible = show.play; allowed = game.canStand(); break;
            case Action::DoubleDown:        visible = show.play; allowed = game.canDoubleDown(); break;
            case Action::Split:             visible = show.play; allowed = game.canSplit(); break;
            case Action::Surrender:         visible = show.play; allowed = game.canSurrender(); break;

            case Action::TakeInsurance:
            case Action::DeclineInsurance:  visible = show.insurance; allowed = game.canTakeInsurance(); break;

            case Action::Chip10:
            case Action::Chip20:
            case Action::Chip50:
                visible = show.betting;
                allowed = canBet && balance >= chipValue(e.action);
                break;

            case Action::ClearBet:          visible = show.betting; allowed = game.bankroll().wager() > 0; break;
            case Action::Deal:              visible = show.betting; allowed = game.canStartRound(); break;
            case Action::Rebuy:             visible = show.rebuy;   allowed = true; break;
        }

        e.visible = visible;
        e.button.setEnabled(visible && !locked && allowed);
        e.button.setHint(visible ? shortKeyName(keys.key(e.action)) : std::string());
    }

    entry(Action::TakeInsurance).button.setText("INSURANCE " + std::to_string(game.insuranceCost()));
    entry(Action::Rebuy).button.setText("REBUY " + std::to_string(game.rebuyAmount()));
}

void ActionBar::perform(Action action, core::Game& game) const {
    switch (action) {
        case Action::Hit:              game.hit(); break;
        case Action::Stand:            game.stand(); break;
        case Action::DoubleDown:       game.doubleDown(); break;
        case Action::Split:            game.split(); break;
        case Action::Surrender:        game.surrender(); break;

        case Action::TakeInsurance:    game.takeInsurance(); break;
        case Action::DeclineInsurance: game.declineInsurance(); break;

        case Action::Chip10:
        case Action::Chip20:
        case Action::Chip50:           game.addToWager(chipValue(action)); break;
        case Action::ClearBet:         game.clearWager(); break;
        case Action::Deal:             game.startRound(); break;

        case Action::Rebuy:            game.rebuy(); break;
    }
}

void ActionBar::updateFocus(const core::Game& game) {
    std::vector<int> gameIds;

    for (const Entry& e : entries_) {
        if (isUsable(e))
            gameIds.push_back(static_cast<int>(e.action));
    }

    std::vector<int> ids = gameIds;
    ids.push_back(MENU_FOCUS_ID);

    const int preferRED = game.isBettingPhase() && isUsable(entry(Action::Deal))
        ? static_cast<int>(Action::Deal)
        : -1;

    const int direction = input::focusDirection();

    if (direction != 0) {
        if (keyboardFocus_)
            focused_ = stepFocus(ids, focused_, direction, preferRED);
        else
            focused_ = resolveFocus(gameIds, focused_, preferRED);

        keyboardFocus_ = true;
    } else if (!(keyboardFocus_ && focused_ == MENU_FOCUS_ID))
        focused_ = resolveFocus(gameIds, focused_, preferRED);
}

bool ActionBar::update(core::Game& game, Vector2 mousePosition, bool locked, const Keybindings& keys) {
    refresh(game, locked, keys);
    menuButton_.setEnabled(true);

    if (input::mouseUsed())
        keyboardFocus_ = false;

    updateFocus(game);

    for (Entry& e : entries_)
        e.button.setFocused(keyboardFocus_ && focused_ == static_cast<int>(e.action));

    menuButton_.setFocused(keyboardFocus_ && focused_ == MENU_FOCUS_ID);

    if (input::confirmPressed()) {
        if (focused_ == MENU_FOCUS_ID)
            return true;

        for (const Entry& e : entries_) {
            if (static_cast<int>(e.action) == focused_ && isUsable(e)) {
                perform(e.action, game);
                return false;
            }
        }
    }

    for (const Entry& e : entries_) {
        if (isUsable(e) && IsKeyPressed(keys.key(e.action))) {
            perform(e.action, game);
            return false;
        }
    }

    if (menuButton_.update(mousePosition))
        return true;

    for (Entry& e : entries_) {
        if (e.button.update(mousePosition)) {
            perform(e.action, game);
            return false;
        }
    }

    return false;
}

void ActionBar::draw() const {
    menuButton_.draw();

    for (const Entry& e : entries_) {
        if (!e.visible)
            continue;

        e.button.draw();

        if (e.chip) {
            const Rectangle bounds = e.button.bounds();

            chips_.drawCentered(*e.chip, graphics::ChipStack::One, bounds.x + CHIP_INSET, bounds.y + bounds.height / 2.0f, CHIP_SCALE);
        }
    }
}

}  // namespace ui
