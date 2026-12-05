
#include "Numerical_Game.h"
#include "Numerical_UI.h"

using namespace std;

int main() {

    auto board = make_shared<NumericalBoard>();

    auto ui = make_shared<NumericalUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);

    game.run();

    return 0;
}
