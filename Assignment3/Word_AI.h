
#pragma once

#include "BoardGame_Framework.h"
#include <string>
#include <optional>

class WordAI : public bgf::Player<char> {
private:
    int minimax(const bgf::Board<char>& board,
        int depth,
        bool maximizing) const;

public:
    WordAI(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
