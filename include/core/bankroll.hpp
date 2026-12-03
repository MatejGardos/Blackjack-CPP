#pragma once

namespace core {

class Bankroll {
public:
    explicit Bankroll(int startingCredits = 500) noexcept;

    bool addToWager(int credits) noexcept;
    bool clearWager() noexcept;

    bool settleWin(int profit) noexcept;
    bool settlePush() noexcept;
    bool settleLoss() noexcept;
    bool settleSurrender() noexcept;
    
    bool settleRound(int totalReturned) noexcept;

    bool rebuy(int credits) noexcept;

    int balance() const noexcept;
    int wager() const noexcept;
    int totalCredits() const noexcept;

private:
    int balance_;
    int wager_ = 0;
};

}  // namespace core
