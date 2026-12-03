#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "ui/logic/layout.hpp"

using Catch::Approx;

TEST_CASE("A single card is centred", "[layout]") {
    const ui::RowLayout row = ui::layoutCardRow(1, 240.0f, 456.0f, 48.0f, 54.0f);

    CHECK(row.startX == Approx(216.0f));
}

TEST_CASE("Cards keep their preferred spacing when there is room", "[layout]") {
    const ui::RowLayout row = ui::layoutCardRow(3, 240.0f, 456.0f, 48.0f, 54.0f);

    CHECK(row.spacing == Approx(54.0f));

    // Total width = 48 + 2 * 54 = 156, centred on 240
    CHECK(row.startX == Approx(240.0f - 78.0f));
}

TEST_CASE("Cards overlap when the row is too wide", "[layout]") {
    constexpr float available = 152.0f;
    constexpr float cardWidth = 48.0f;

    const ui::RowLayout row = ui::layoutCardRow(5, 80.0f, available, cardWidth, 54.0f);

    CHECK(row.spacing < 54.0f);
    CHECK(row.spacing > 0.0f);

    const float totalWidth = cardWidth + 4.0f * row.spacing;

    CHECK(totalWidth == Approx(available));
    CHECK(row.startX == Approx(80.0f - available / 2.0f));
}

TEST_CASE("Spacing never goes negative", "[layout]") {
    const ui::RowLayout row = ui::layoutCardRow(10, 80.0f, 20.0f, 48.0f, 54.0f);

    CHECK(row.spacing == Approx(0.0f));
}

TEST_CASE("An empty row doesn't blow up", "[layout]") {
    const ui::RowLayout row = ui::layoutCardRow(0, 240.0f, 456.0f, 48.0f, 54.0f);

    CHECK(row.startX == Approx(216.0f));
}

TEST_CASE("Hand slots divide the width evenly", "[layout]") {
    CHECK(ui::slotCenterX(0, 1, 480.0f) == Approx(240.0f));

    CHECK(ui::slotCenterX(0, 2, 480.0f) == Approx(120.0f));
    CHECK(ui::slotCenterX(1, 2, 480.0f) == Approx(360.0f));

    CHECK(ui::slotCenterX(0, 3, 480.0f) == Approx(80.0f));
    CHECK(ui::slotCenterX(1, 3, 480.0f) == Approx(240.0f));
    CHECK(ui::slotCenterX(2, 3, 480.0f) == Approx(400.0f));
}
