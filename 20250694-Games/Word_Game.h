
#pragma once

#include "BoardGame_Framework.h"
#include <unordered_set>
#include <string>

class WordBoard : public bgf::Board<char> {

private:
    static constexpr char BLANK = ' ';


    int owners[3][3]{};

   
    std::unordered_set<std::string> dictionary;


    int winning_owner = 0;

    void load_dictionary();

    bool has_valid_word() const;

public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class WordRandomPlayer : public bgf::Player<char>
{
public:
    WordRandomPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
