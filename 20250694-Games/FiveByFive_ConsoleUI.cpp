#include "FiveByFive_ConsoleUI.h"
#include "FiveByFive_AI.h"


FiveByFiveConsoleUI::FiveByFiveConsoleUI(): bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FiveByFiveConsoleUI::setup_players() {

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {

        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFiveAI>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
      
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>>
FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol()
        << "), enter row and column (0 to 4): ";

    while (!(std::cin >> x >> y) ||
        x < 0 || x > 4 ||
        y < 0 || y > 4) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
