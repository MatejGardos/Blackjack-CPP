#include "core/hand.hpp"

#include <stdexcept>

namespace core {

void Hand::addCard(Card card) {
    cards_.push_back(card);
}

Card Hand::removeCard(std::size_t index) {
    if (index >= cards_.size())
        throw std::out_of_range("Cannot remove card: index out of range");

    Card card = cards_[index];

    cards_.erase(cards_.begin() + index);

    return card;
}

void Hand::clear() noexcept {
    cards_.clear();
}

HandValue Hand::evaluate() const noexcept {
    int total = 0;
    int aces = 0;

    for (const Card& card : cards_) {
        if (card.isAce()) {
            total += 11;
            aces++;
        } else {
            total += card.blackjackValue();
        }
    }

    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }

    return HandValue{
        total,
        aces > 0
    };
}

int Hand::value() const noexcept {
    return evaluate().total;
}

bool Hand::isSoft() const noexcept {
    return evaluate().soft;
}

bool Hand::isBust() const noexcept {
    return value() > 21;
}

bool Hand::isBlackjack() const noexcept {
    return cards_.size() == 2 && value() == 21;
}

std::size_t Hand::size() const noexcept {
    return cards_.size();
}

const std::vector<Card>& Hand::cards() const noexcept {
    return cards_;
}

}  // namespace core
