#pragma once

#include <cstdint>

namespace core {

enum class Suit : std::uint8_t {
    Hearts,
    Diamonds,
    Spades,
    Clubs
};

enum class Rank : std::uint8_t {
    Ace = 1,
    Two,
    Three,
    Four,
    Five,
    Six,
    Seven,
    Eight,
    Nine,
    Ten,
    Jack,
    Queen,
    King
};

struct Card {
    Suit suit;
    Rank rank;
    int dealOrder = 0;

    constexpr int blackjackValue() const noexcept {
        const int value = static_cast<int>(rank);

        if (value == 1)
            return 11;

        if (value >= 10)
            return 10;

        return value;
    }

    constexpr bool isAce() const noexcept {
        return rank == Rank::Ace;
    }
};

}  // namespace core
