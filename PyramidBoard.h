
#pragma once

#include "BoardGame_Framework.h"

using namespace std;

class PyramidBoard : public bgf::Board<char> {

public:

    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    bool check_rows(char symbol) const;

    bool check_columns(char symbol) const;

    bool check_diagonals(char symbol) const;

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool undo_move(const bgf::Move<char>& move) override;

    unique_ptr<bgf::Board<char>> clone() const override;
};
class PyramidAIPlayer : public bgf::Player<char> {

private:

    int minimax(bgf::Board<char>& currentBoard,
                const bgf::Player<char>& opponent,
                char currentSymbol,
                int depth) const;

public:

    PyramidAIPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};


class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
    PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};