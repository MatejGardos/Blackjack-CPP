#pragma once

#include "core/card.hpp"

#include <cstddef>
#include <random>
#include <vector>

namespace core {

class Deck {
public:
    Deck();

    explicit Deck(std::uint32_t seed);

    static Deck stacked(const std::vector<Card>& drawOrder);

    void reset();
    void shuffle();

    Card draw();

    std::size_t remaining() const noexcept;

    int backVariant() const noexcept;

private:
    std::vector<Card> cards_;
    std::mt19937 rng_;
    int backVariant_ = -1;
};

}  // namespace core
