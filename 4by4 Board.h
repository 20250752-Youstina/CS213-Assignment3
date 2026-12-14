
#pragma once

#include "BoardGame_Framework.h"

class FourByFourBoard : public bgf::Board<char> {
public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;
};
