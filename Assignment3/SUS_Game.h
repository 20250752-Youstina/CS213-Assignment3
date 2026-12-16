#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_first = 0;          
    int score_second = 0;           
    char first_player_symbol = 'S'; 
    int count_new_sus(int x, int y, char sym) const;

public:
    SUSBoard();

    void set_first_player_symbol(char sym);

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score_first() const { return score_first; }
    int get_score_second() const { return score_second; }
    char get_cell_value(int x, int y) const;
    int preview_gain(int x, int y, char sym) const;
};

class SUSSmartAIPlayer : public bgf::Player<char> {
private:
    const SUSBoard* sus_board;

    int evaluate_move(int r, int c) const;

public:
    SUSSmartAIPlayer(const std::string& name, char symbol, const SUSBoard* board);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
private:
    SUSBoard* board_ref;

public:
    explicit SUSConsoleUI(SUSBoard* board = nullptr);

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
