
#include "WordConsoleUI.h"
#include "Word_Game.h"
#include "Word_AI.h"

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

    std::cout << player.get_name() << ", enter row (0-2): ";
    std::cin >> x;

    std::cout << "Enter column (0-2): ";
    std::cin >> y;

    std::cout << "Enter letter: ";
    std::cin >> letter;

    letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(letter))
        );

    return bgf::Move<char>(x, y, letter);
}
