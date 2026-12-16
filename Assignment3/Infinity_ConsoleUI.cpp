#include "Infinity_ConsoleUI.h"
#include "Infinity_Game.h"
#include <iostream>
InfinityConsoleUI::InfinityConsoleUI(): bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
InfinityConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string name;
    bgf::PlayerType type;
    for (int i = 0; i < 2; i++)
    {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string label = "Player " + std::to_string(i + 1);
        name = prompt_player_name(label);
        type = prompt_player_type(label);
        if (type == bgf::PlayerType::HUMAN)
        {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        else if (type == bgf::PlayerType::RANDOM)
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
    }

    return players;
}

std::optional<bgf::Move<char>>
InfinityConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    std::cout << player.get_name()<< " (" << player.get_symbol()<< "), enter your move (row and column): ";
    std::cin >> x >> y;

    return bgf::Move<char>(x, y, player.get_symbol());
}