#include "WordConsoleUI.h"
#include "Word_Game.h"
#include "Word_AI.h"
#include <limits>
#include <iostream>
#include <cctype>

// Constructor
WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

// Setup Players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
WordConsoleUI::setup_players()
{
    auto create_player = [this](
        const std::string& label,
        char symbol
        ) -> std::shared_ptr<bgf::Player<char>>
        {
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);

            switch (type)
            {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<WordRandomPlayer>(name, symbol);

            case bgf::PlayerType::AI:
                return std::make_shared<WordAI>(name, symbol);

            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(
                    name, symbol, bgf::PlayerType::HUMAN
                );
            }
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

// Get Human Move
std::optional<bgf::Move<char>>
WordConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    char letter;

    std::cout << player.get_name() << ", enter row and column (0-2): ";
    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    std::cout << "Enter letter: ";
    while (!(std::cin >> letter) ||
        !std::isalpha(static_cast<unsigned char>(letter)))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter one letter (A-Z): ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(letter))
        );

    return bgf::Move<char>(x, y, letter);
}