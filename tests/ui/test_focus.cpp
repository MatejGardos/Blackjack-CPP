#include <catch2/catch_test_macros.hpp>

#include "ui/logic/focus.hpp"

using ui::resolveFocus;
using ui::stepFocus;

TEST_CASE("Tab moves focus forwards and wraps around", "[focus]") {
    const std::vector<int> ids = { 3, 5, 8 };

    CHECK(stepFocus(ids, 3, +1) == 5);
    CHECK(stepFocus(ids, 5, +1) == 8);
    CHECK(stepFocus(ids, 8, +1) == 3);
}

TEST_CASE("Shift+Tab moves focus backwards and wraps around", "[focus]") {
    const std::vector<int> ids = { 3, 5, 8 };

    CHECK(stepFocus(ids, 8, -1) == 5);
    CHECK(stepFocus(ids, 5, -1) == 3);
    CHECK(stepFocus(ids, 3, -1) == 8);
}

TEST_CASE("The first Tab lands on the preferred item, or else the first/last", "[focus]") {
    const std::vector<int> ids = { 3, 5, 8 };

    CHECK(stepFocus(ids, -1, +1) == 3);
    CHECK(stepFocus(ids, -1, -1) == 8);
    CHECK(stepFocus(ids, -1, +1, 5) == 5);
    CHECK(stepFocus(ids, 99, +1, 8) == 8);
    CHECK(stepFocus(ids, -1, +1, 99) == 3);
}

TEST_CASE("A single item keeps the focus", "[focus]") {
    CHECK(stepFocus({ 7 }, 7, +1) == 7);
    CHECK(stepFocus({ 7 }, 7, -1) == 7);
}

TEST_CASE("Nothing can be focused when there are no items", "[focus]") {
    CHECK(stepFocus({}, 3, +1) == -1);
    CHECK(resolveFocus({}, 3) == -1);
}

TEST_CASE("resolveFocus keeps the current item while it's still available", "[focus]") {
    const std::vector<int> ids = { 3, 5, 8 };

    CHECK(resolveFocus(ids, 5, 8) == 5);
}

TEST_CASE("resolveFocus falls back to the preferred item, then the first", "[focus]") {
    const std::vector<int> ids = { 3, 5, 8 };

    CHECK(resolveFocus(ids, 99, 8) == 8);
    CHECK(resolveFocus(ids, 99) == 3);
    CHECK(resolveFocus(ids, -1, 99) == 3);
}
