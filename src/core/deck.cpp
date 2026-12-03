#include "core/deck.hpp"

#include <algorithm>
#include <stdexcept>

namespace core {

Deck::Deck() : rng_(std::random_device{}()) {
    reset();
    shuffle();
}

Deck::Deck(std::uint32_t seed) : rng_(seed) {
    reset();
    shuffle();
}

Deck Deck::stacked(const std::vector<Card>& drawOrder) {
    Deck deck(0u);

    deck.cards_.assign(drawOrder.rbegin(), drawOrder.rend());

    return deck;
}

void Deck::reset(){
    cards_.clear();
    cards_.reserve(52);

    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 1; rank <= 13; rank++) {
            cards_.push_back(Card{
                static_cast<Suit>(suit),
                static_cast<Rank>(rank)
            });
        }
    }
}

void Deck::shuffle() {
    std::shuffle(
        cards_.begin(),
        cards_.end(),
        rng_
    );

    std::uniform_int_distribution<int> distribution(0, 3);
    int nextColor = distribution(rng_);

    backVariant_ = nextColor * 2;
}

Card Deck::draw() {
    if (cards_.empty())
        throw std::out_of_range("Cannot draw from an empty deck.");

    Card card = cards_.back();
    cards_.pop_back();

    return card;
}

std::size_t Deck::remaining() const noexcept {
    return cards_.size();
}

int Deck::backVariant() const noexcept {
    return backVariant_;
}

}  // namespace core
