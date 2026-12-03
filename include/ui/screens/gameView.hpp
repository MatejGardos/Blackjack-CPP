#pragma once

#include "core/game.hpp"
#include "graphics/cardRenderer.hpp"
#include "ui/logic/dealPacer.hpp"

#include <cstddef>
#include <vector>

namespace ui {

class GameView {
public:
    GameView(const graphics::CardRenderer& cards, const DealPacer& pacer);

    void draw(const core::Game& game) const;

private:
    const graphics::CardRenderer& cards_;
    const DealPacer& pacer_;

    void drawHud(const core::Game& game) const;
    void drawDealer(const core::Game& game) const;
    void drawPlayerHand(const core::Game& game, std::size_t index) const;
    void drawCenterMessage(const core::Game& game) const;

    void drawCardRow(
        const std::vector<core::Card>& cards,
        float centerX,
        float y,
        float availableWidth,
        bool hideSecondCard,
        int backVariant
    ) const;
};

}  // namespace ui
