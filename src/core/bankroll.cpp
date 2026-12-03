#include "core/bankroll.hpp"

#include <limits>

namespace core {

Bankroll::Bankroll(int startingCredits) noexcept : balance_(startingCredits > 0 ? startingCredits : 0) {}

bool Bankroll::addToWager(int credits) noexcept {
    if (credits <= 0)
        return false;

    if (balance_ < credits)
        return false;

    balance_ -= credits;
    wager_ += credits;

    return true;
}

bool Bankroll::clearWager() noexcept {
    if (wager_ <= 0)
        return false;

    balance_ += wager_;
    wager_ = 0;

    return true;
}

bool Bankroll::settleWin(int profit) noexcept {
    if (wager_ <= 0 || profit < 0)
        return false;

    const long long totalReturned = static_cast<long long>(wager_) + profit;
    if (totalReturned > std::numeric_limits<int>::max())
        return false;

    return settleRound(static_cast<int>(totalReturned));
}

bool Bankroll::settlePush() noexcept {
    if (wager_ <= 0)
        return false;

    return settleRound(wager_);
}

bool Bankroll::settleLoss() noexcept {
    if (wager_ <= 0)
        return false;

    return settleRound(0);
}

bool Bankroll::settleSurrender() noexcept {
    if (wager_ <= 0 || wager_ % 2 != 0)
        return false;

    return settleRound(wager_ / 2);
}

bool Bankroll::settleRound(int totalReturned) noexcept {
    if (wager_ <= 0 || totalReturned < 0)
        return false;

    if (totalReturned > std::numeric_limits<int>::max() - balance_)
        return false;

    balance_ += totalReturned;
    wager_ = 0;

    return true;
}

bool Bankroll::rebuy(int credits) noexcept {
    if (credits <= 0 || wager_ != 0)
        return false;

    if (balance_ > std::numeric_limits<int>::max() - credits)
        return false;

    balance_ += credits;

    return true;
}

int Bankroll::balance() const noexcept {
    return balance_;
}

int Bankroll::wager() const noexcept {
    return wager_;
}

int Bankroll::totalCredits() const noexcept {
    return balance_ + wager_;
}

}  // namespace core
