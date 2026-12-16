#pragma once
#include "BoardGame_Framework.h"
#include <deque>

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::deque<std::pair<int, int>> history;  

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
