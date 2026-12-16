#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "Memory_Game_UI.h"
#include "Numerical_Game.h"
#include "Numerical_UI.h"
#include "Infinity_Game.h"
#include "Infinity_ConsoleUI.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FiveByFive_Game.h"
#include "FiveByFive_ConsoleUI.h"
#include "FiveByFive_AI.h"
#include "Word_Game.h"
#include "WordConsoleUI.h"
#include "Word_AI.h"
#include "4by4 Board.h"
#include "FourByFourAI.h"
#include "FourByFourConsoleUI.h"
#include "PyramidBoard.h"
#include "PyramidAI.h"
#include "PyramidConsoleUI.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include <iostream>
#include <limits>

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_numerical() {
    auto ui = std::make_shared<NumericalUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_sus() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSConsoleUI>(board.get());
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    std::cout << "Final score: " << players[0]->get_name() << " " << board->get_score_first()
        << " | " << players[1]->get_name() << " " << board->get_score_second() << "\n";
}
void play_four_in_a_row() {
    auto board = std::make_shared<FourInARowBoard>();
    auto ui = std::make_shared<FourInARowConsoleUI>(board.get());
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_five_by_five() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_four_by_four() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << " 1. Memory Tic-Tac-Toe\n"
            << " 2. Numerical Tic-Tac-Toe\n"
            << " 3. Infinity Tic-Tac-Toe\n"
            << " 4. SUS\n"
            << " 5. Four-in-a-row\n"
            << " 6. 5x5 Tic-Tac-Toe\n"
            << " 7. Word Tic-Tac-Toe\n"
            << " 8. 4x4 Tic-Tac-Toe\n"
            << " 9. Pyramid Tic-Tac-Toe\n"
            << "10. Misere Tic-Tac-Toe\n"
            << "11. Diamond Tic-Tac-Toe\n"
            << " 0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1: play_memory(); break;
        case 2: play_numerical(); break;
        case 3: play_infinity(); break;
        case 4: play_sus(); break;
        case 5: play_four_in_a_row(); break;
        case 6: play_five_by_five(); break;
        case 7: play_word(); break;
        case 8: play_four_by_four(); break;
        case 9: play_pyramid(); break;
        case 10: play_misere(); break;
        case 11: play_diamond(); break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}