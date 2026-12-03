#pragma once

#include "core/card.hpp"

#include <cstddef>
#include <vector>

namespace core {

struct HandValue {
    int total = 0;
    bool soft = false;
};

class Hand {
public:
    void addCard(Card card);
    Card removeCard(std::size_t index);
    
    void clear() noexcept;

    HandValue evaluate() const noexcept;

    int value() const noexcept;
    bool isSoft() const noexcept;
    bool isBust() const noexcept;
    bool isBlackjack() const noexcept;

    std::size_t size() const noexcept;

    const std::vector<Card>& cards() const noexcept;

private:
    std::vector<Card> cards_;
};

}  // namespace core
