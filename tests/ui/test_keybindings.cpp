#include <catch2/catch_test_macros.hpp>

#include "ui/logic/keybindings.hpp"

#include <set>

using ui::Action;
using ui::Keybindings;

namespace {

constexpr int A = 'A';
constexpr int Z = 'Z';
constexpr int Space = 32;
constexpr int Tab = 258;
constexpr int Enter = 257;
constexpr int Escape = 256;
constexpr int Left = 263;

}  // namespace

TEST_CASE("Default keys are all different", "[keys]") {
    const Keybindings keys;

    std::set<int> seen;
    for (Action action : ui::AllActions)
        seen.insert(keys.key(action));

    CHECK(seen.size() == ui::ACTION_COUNT);
}

TEST_CASE("Default keys", "[keys]") {
    const Keybindings keys;

    CHECK(keys.key(Action::Hit) == 'H');
    CHECK(keys.key(Action::Stand) == 'S');
    CHECK(keys.key(Action::Deal) == Space);

    for (Action action : ui::AllActions)
        CHECK_FALSE(Keybindings::isReserved(keys.key(action)));
}

TEST_CASE("Looking up an action by key", "[keys]") {
    const Keybindings keys;

    REQUIRE(keys.actionFor('H').has_value());
    CHECK(*keys.actionFor('H') == Action::Hit);
    CHECK_FALSE(keys.actionFor(Z).has_value());
}

TEST_CASE("Rebinding to a free key", "[keys]") {
    Keybindings keys;

    REQUIRE(keys.rebind(Action::Hit, Z));

    CHECK(keys.key(Action::Hit) == Z);
    CHECK(*keys.actionFor(Z) == Action::Hit);
    CHECK_FALSE(keys.actionFor('H').has_value());
}

TEST_CASE("Rebinding to a key that's taken swaps the two actions", "[keys]") {
    Keybindings keys;

    REQUIRE(keys.rebind(Action::Hit, 'S'));

    CHECK(keys.key(Action::Hit) == 'S');
    CHECK(keys.key(Action::Stand) == 'H');

    std::set<int> seen;
    for (Action action : ui::AllActions)
        seen.insert(keys.key(action));

    CHECK(seen.size() == ui::ACTION_COUNT);
}

TEST_CASE("Rebinding an action to the key it already has changes nothing", "[keys]") {
    Keybindings keys;

    REQUIRE(keys.rebind(Action::Hit, 'H'));

    CHECK(keys.key(Action::Hit) == 'H');
    CHECK(keys.key(Action::Stand) == 'S');
}

TEST_CASE("Reserved and invalid keys are refused", "[keys]") {
    Keybindings keys;

    CHECK_FALSE(keys.rebind(Action::Hit, Tab));
    CHECK_FALSE(keys.rebind(Action::Hit, Enter));
    CHECK_FALSE(keys.rebind(Action::Hit, Escape));
    CHECK_FALSE(keys.rebind(Action::Hit, Left));
    CHECK_FALSE(keys.rebind(Action::Hit, 0));
    CHECK_FALSE(keys.rebind(Action::Hit, -5));
    CHECK_FALSE(keys.rebind(Action::Hit, 99999));

    CHECK(keys.key(Action::Hit) == 'H');
}

TEST_CASE("Reset restores the defaults", "[keys]") {
    Keybindings keys;
    keys.rebind(Action::Hit, Z);
    keys.rebind(Action::Deal, A);

    keys.resetToDefaults();

    CHECK(keys.key(Action::Hit) == 'H');
    CHECK(keys.key(Action::Deal) == Space);
}

TEST_CASE("Bindings survive being saved and loaded", "[keys][save]") {
    Keybindings original;
    original.rebind(Action::Hit, Z);
    original.rebind(Action::Stand, 'H');
    original.rebind(Action::Deal, A);

    Keybindings loaded;
    loaded.deserialize(original.serialize());

    for (Action action : ui::AllActions)
        CHECK(loaded.key(action) == original.key(action));
}

TEST_CASE("A fully swapped set of keys loads correctly", "[keys][save]") {
    Keybindings original;
    original.rebind(Action::Hit, 'S');

    Keybindings loaded;
    loaded.deserialize(original.serialize());

    CHECK(loaded.key(Action::Hit) == 'S');
    CHECK(loaded.key(Action::Stand) == 'H');
}

TEST_CASE("Loading ignores anything it doesn't understand", "[keys][save]") {
    Keybindings keys;

    keys.deserialize(
        "hit=90\n"
        "nonsense\n"
        "unknownaction=65\n"
        "stand=abc\n"
        "split=258\n"        // reserved
        "deal=-3\n"
        "\n"
        "  surrender = 88  \n"
    );

    CHECK(keys.key(Action::Hit) == 90);
    CHECK(keys.key(Action::Stand) == 'S');       // unchanged
    CHECK(keys.key(Action::Split) == 'P');       // unchanged
    CHECK(keys.key(Action::Deal) == Space);     // unchanged
    CHECK(keys.key(Action::Surrender) == 88);

    std::set<int> seen;
    for (Action action : ui::AllActions)
        seen.insert(keys.key(action));

    CHECK(seen.size() == ui::ACTION_COUNT);
}

TEST_CASE("Loading accepts semicolons as separators and empty input", "[keys][save]") {
    Keybindings keys;

    keys.deserialize("hit=90;stand=88");

    CHECK(keys.key(Action::Hit) == 90);
    CHECK(keys.key(Action::Stand) == 88);

    keys.deserialize("");

    CHECK(keys.key(Action::Hit) == 90);
}

TEST_CASE("Key names", "[keys]") {
    CHECK(ui::keyName('H') == "H");
    CHECK(ui::keyName('7') == "7");
    CHECK(ui::keyName(Space) == "SPACE");
    CHECK(ui::keyName(290) == "F1");
    CHECK(ui::keyName(301) == "F12");
    CHECK(ui::keyName(321) == "NUM 1");
    CHECK(ui::keyName(340) == "SHIFT");
    CHECK(ui::keyName(46) == ".");

    CHECK(ui::shortKeyName(Space) == "SPC");
    CHECK(ui::shortKeyName('H') == "H");
    CHECK(ui::shortKeyName(340) == "SHI");
}

TEST_CASE("Action ids are unique", "[keys]") {
    std::set<std::string> ids;
    std::set<std::string> labels;

    for (Action action : ui::AllActions) {
        ids.insert(ui::actionId(action));
        labels.insert(ui::actionLabel(action));
    }

    CHECK(ids.size() == ui::ACTION_COUNT);
    CHECK(labels.size() == ui::ACTION_COUNT);
}
