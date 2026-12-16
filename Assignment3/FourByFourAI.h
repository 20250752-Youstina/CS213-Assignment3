
#pragma once

#include "4by4 Board.h"

using namespace std;

class FourByFourAIPlayer : public bgf::Player<char> {
private:
    int evaluate_board(
        const bgf::Board<char>& board,
        char opponentSymbol
    ) const;

    int minimax(
        bgf::Board<char>& board,
        const bgf::Player<char>& opponent,
        char currentSymbol,
        int depth
    ) const;

public:
    FourByFourAIPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};
