#include "BoardGame_Framework.h"

#include "FiveByFive_Game.h"
#include "FiveByFive_ConsoleUI.h"

#include "Word_Game.h"
#include "WordConsoleUI.h"

#include <iostream>
#include <limits>

// Play Five By Five
void play_five_by_five() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Play Word Tic Tac Toe
void play_word_game() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Five By Five Instructions
void show_five_by_five_instructions() {
    std::cout << "\n===== Five By Five Instructions =====\n";
    std::cout << "1. The board is 5x5.\n";
    std::cout << "2. Players take turns placing X and O.\n";
    std::cout << "3. The game ends when only one cell is empty.\n";
    std::cout << "4. The player with more three-in-a-row sequences wins.\n";
}

// Word Game Instructions
void show_word_instructions() {
    std::cout << "\n===== Word Tic Tac Toe Instructions =====\n";
    std::cout << "1. The board is 3x3.\n";
    std::cout << "2. Players take turns placing letters.\n";
    std::cout << "3. Letters can form words horizontally, vertically, or diagonally.\n";
    std::cout << "4. The first player to form a valid 3-letter word wins.\n";
    std::cout << "5. A valid word must exist in dic.txt.\n";
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "       Board Games Menu\n"
            << "==============================\n"
            << "1. Five By Five Game\n"
            << "2. Word Tic Tac Toe\n"
            << "3. Five By Five Instructions\n"
            << "4. Word Game Instructions\n"
            << "0. Exit\n"
            << "Choose an option: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        switch (choice) {
        case 1:
            play_five_by_five();
            break;

        case 2:
            play_word_game();
            break;

        case 3:
            show_five_by_five_instructions();
            break;

        case 4:
            show_word_instructions();
            break;

        case 0:
            return 0;

        default:
            std::cout << "Invalid choice. Try again.\n";
        }
    }
}
