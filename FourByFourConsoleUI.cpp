
#include "FourByFourConsoleUI.h"
#include <limits>

using namespace std;


array<shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players() {

    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        char s = (i == 0) ? 'X' : 'O';

        string label = (i == 0) ? "Player 1" : "Player 2";

        string name = prompt_player_name(label);
        auto type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {

            players[i] = make_shared<bgf::Player<char>>(
                name, s, type
            );
        }
        else if (type == bgf::PlayerType::RANDOM) {

            players[i] = make_shared<bgf::RandomPlayer<char>>(
                name, s
            );
        }
        else {

            players[i] = make_shared<FourByFourAIPlayer>(
                name, s
            );
        }
    }

    return players;
}


optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int fromX, fromY, x, y;

    cout << player.get_name() << " ("
         << player.get_symbol()
         << ") enter source row, source column, "
         << "destination row and destination column: ";

    if (!(cin >> fromX >> fromY >> x >> y)) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return nullopt;
    }

    return bgf::Move<char>(
        x, y, player.get_symbol(), fromX, fromY
    );
}
