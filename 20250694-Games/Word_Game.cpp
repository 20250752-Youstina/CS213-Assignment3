#include "Word_Game.h"
#include <fstream>
#include <iostream>
#include <cctype>
#include <random>
WordBoard::WordBoard(): bgf::Board<char>(3, 3, BLANK)
{
    load_dictionary();
}
void WordBoard::load_dictionary()
{
    std::ifstream file("dic.txt");

    if (!file.is_open())
    {
        std::cout << "Error: Cannot open dic.txt\n";
        return;
    }

    std::string word;

    while (file >> word)
    {
        dictionary.insert(word);
    }

    file.close();
}
bool WordBoard::has_valid_word() const
{
   
    for (int i = 0; i < 3; i++)
    {
        std::string word;

        for (int j = 0; j < 3; j++)
        {
            word += board[i][j];
        }

        if (dictionary.count(word))
            return true;
    }

 
    for (int j = 0; j < 3; j++)
    {
        std::string word;

        for (int i = 0; i < 3; i++)
        {
            word += board[i][j];
        }

        if (dictionary.count(word))
            return true;
    }

    std::string word1;
    for (int i = 0; i < 3; i++)
    {
        word1 += board[i][i];
    }

    if (dictionary.count(word1))
        return true;


    std::string word2;
    for (int i = 0; i < 3; i++)
    {
        word2 += board[i][2 - i];
    }

    if (dictionary.count(word2))
        return true;

    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();

    int y = move.get_y();

    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));

    if (letter < 'A' || letter > 'Z')
        return false;

    int current_owner = (n_moves % 2) + 1;

    board[x][y] = letter;

    owners[x][y] = current_owner;

    ++n_moves;

    if (has_valid_word())
    {
        winning_owner = current_owner;
    }

    return true;
}
bool WordBoard::is_win(const bgf::Player<char>& player) const
{
    int player_id = player.get_symbol() - '0';

    return winning_owner == player_id;
}
bool WordBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && winning_owner == 0;
}
bool WordBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    owners[x][y] = 0;
    --n_moves;
    winning_owner = 0;

    return true;
}
std::unique_ptr<bgf::Board<char>> WordBoard::clone() const
{
    return std::make_unique<WordBoard>(*this);
}
std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}
WordRandomPlayer::WordRandomPlayer(std::string name, char symbol): bgf::Player<char>(name, symbol, bgf::PlayerType::RANDOM)
{
}
std::optional<bgf::Move<char>> WordRandomPlayer::choose_move()
{
    if (this->boardPtr == nullptr)
        return std::nullopt;

    auto moves = this->boardPtr->get_valid_moves('A');

    if (moves.empty())
        return std::nullopt;

    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<int> cell_dist(
        0, static_cast<int>(moves.size()) - 1
    );

    auto selected = moves[cell_dist(rng)];

    std::uniform_int_distribution<int> letter_dist('A', 'Z');

    char letter = static_cast<char>(letter_dist(rng));

    return bgf::Move<char>(
        selected.get_x(),
        selected.get_y(),
        letter
    );
}
