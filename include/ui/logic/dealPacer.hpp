#pragma once

#include "core/game.hpp"

namespace ui {

class DealPacer {
public:
    explicit DealPacer(float secondsPerStep);

    void update(float deltaSeconds, const core::Game& game);

    bool isVisible(const core::Card& card) const noexcept;
    core::Hand visibleHand(const core::Hand& hand) const;
    bool holeCardFaceUp(const core::Game& game) const noexcept;
    bool isBusy(const core::Game& game) const noexcept;

private:
    float secondsPerStep_;
    float timer_;
    int revealed_ = 0;
    bool holeFlipped_ = false;

    bool holeCardDue(const core::Game& game) const noexcept;
};

}  // namespace ui