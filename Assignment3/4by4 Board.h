
#pragma once

#include "BoardGame_Framework.h"

using namespace std;

class FourByFourBoard : public bgf::Board<char> {
public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool undo_move(const bgf::Move<char>& move) override;

    unique_ptr<bgf::Board<char>> clone() const override;
};
