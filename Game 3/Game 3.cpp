
#include "BoardGame_Framework.h"
#include "Infinity_Game.h"
#include "Infinity_ConsoleUI.h"

#include <iostream>
#include <memory>

int main()
{
    std::cout << "\n==============================\n";
    std::cout << "     INFINITY TIC-TAC-TOE\n";
    std::cout << "==============================\n";

    auto ui = std::make_shared<InfinityConsoleUI>();

    auto board = std::make_shared<InfinityBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();

    return 0;
}
