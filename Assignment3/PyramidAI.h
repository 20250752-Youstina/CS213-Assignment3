
#pragma once

#include "BoardGame_Framework.h"

using namespace std;

class PyramidAIPlayer : public bgf::Player<char> {
private:
    int minimax(
        bgf::Board<char>& board,
        const bgf::Player<char>& opponent,
        char currentSymbol,
        int depth
    ) const;

public:
    PyramidAIPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};
