
#include "Numerical_UI.h"

using namespace std;

NumericalUI::NumericalUI()
    : bgf::ConsoleUI<int>(3) {
}

array<shared_ptr<bgf::Player<int>>, 2>
NumericalUI::setup_players() {

    array<shared_ptr<bgf::Player<int>>, 2> players;

    string name1 = prompt_player_name("Player 1 (Odd)");
    bgf::PlayerType type1 = choose_player_type("Player 1");

    if (type1 == bgf::PlayerType::RANDOM) {
        players[0] = make_shared<bgf::RandomPlayer<int>>(name1, 1);
    }
    else {
        players[0] = make_shared<bgf::Player<int>>(
            name1, 1, bgf::PlayerType::HUMAN
        );
    }

    string name2 = prompt_player_name("Player 2 (Even)");
    bgf::PlayerType type2 = choose_player_type("Player 2");

    if (type2 == bgf::PlayerType::RANDOM) {
        players[1] = make_shared<bgf::RandomPlayer<int>>(name2, 2);
    }
    else {
        players[1] = make_shared<bgf::Player<int>>(
            name2, 2, bgf::PlayerType::HUMAN
        );
    }

    return players;
}

optional<bgf::Move<int>>
NumericalUI::get_human_move(const bgf::Player<int>& player) {

    const bgf::Board<int>* board = player.get_board_ptr();

    if (board == nullptr)
        return nullopt;

    vector<bgf::Move<int>> validMoves =
        board->get_valid_moves(player.get_symbol());

    if (validMoves.empty())
        return nullopt;

    int row, column, number;

    cout << "\n" << player.get_name() << "'s turn.\n";

    if (player.get_symbol() == 1)
        cout << "Available numbers: 1, 3, 5, 7, 9\n";
    else
        cout << "Available numbers: 2, 4, 6, 8\n";

    while (true) {

        cout << "Enter row (0-2): ";
        if (!(cin >> row)) {
            clear_input();
            continue;
        }

        cout << "Enter column (0-2): ";
        if (!(cin >> column)) {
            clear_input();
            continue;
        }

        cout << "Enter number: ";
        if (!(cin >> number)) {
            clear_input();
            continue;
        }

        for (const auto& move : validMoves) {

            if (move.get_x() == row &&
                move.get_y() == column &&
                move.get_symbol() == number) {

                return move;
            }
        }

        cout << "Invalid move. Try again.\n";
    }
}

bgf::PlayerType
NumericalUI::choose_player_type(const string& label) {

    int choice;

    while (true) {

        cout << "\nChoose " << label << " type:\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "> ";

        if (cin >> choice && (choice == 1 || choice == 2))
            break;

        clear_input();
        cout << "Invalid choice. Enter 1 or 2.\n";
    }

    if (choice == 2)
        return bgf::PlayerType::RANDOM;

    return bgf::PlayerType::HUMAN;
}

void NumericalUI::clear_input() {

    cin.clear();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
