#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int rows = 6;
    static constexpr int cols = 7;

    bool has_four_inarow(char sym) const;

public:
    FourInARowBoard();

    int lowest_empty_row(int col) const;
    char get_cell_value(int r, int c) const;
    bool would_win(int col, char sym) const;
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class FourInARowSmartAIPlayer : public bgf::Player<char> {
private:
    const FourInARowBoard* game_board;

    int evaluate_column(int col) const;

public:
    FourInARowSmartAIPlayer(const std::string& name, char symbol, const FourInARowBoard* board);
    std::optional<bgf::Move<char>> choose_move() override;
};
class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
private:
    const FourInARowBoard* board_ref;

public:
    explicit FourInARowConsoleUI(const FourInARowBoard* board = nullptr);

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};