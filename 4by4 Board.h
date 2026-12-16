
#pragma once

#include "BoardGame_Framework.h"

using namespace std;

class FourByFourBoard : public bgf::Board<char> {

public:

    FourByFourBoard();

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



class FourByFourAIPlayer : public bgf::Player<char> {

private:

    mt19937 rng{ random_device{}() };

    int evaluate_board(const bgf::Board<char>& currentBoard,
                       char opponentSymbol) const;

    int minimax(bgf::Board<char>& currentBoard,
                const bgf::Player<char>& opponent,
                char currentSymbol,
                int depth) const;

public:

    FourByFourAIPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {

public:

    FourByFourConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};