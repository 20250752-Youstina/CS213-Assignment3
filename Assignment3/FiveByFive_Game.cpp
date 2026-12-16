
#include "FiveByFive_Game.h"

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}


bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != BLANK)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}


int FiveByFiveBoard::count_sequences(char symbol) const {

    int count = 0;

   

    int dx[] = { 0, 1, 1, -1 };
    int dy[] = { 1, 0, 1, 1 };

    for (int i = 0; i < 5; i++) {

        for (int j = 0; j < 5; j++) {

            for (int d = 0; d < 4; d++) {

                int x2 = i + 2 * dx[d];
                int y2 = j + 2 * dy[d];

                if (!in_bounds(x2, y2))
                    continue;

                if (board[i][j] == symbol &&
                    board[i + dx[d]][j + dy[d]] == symbol &&
                    board[x2][y2] == symbol) {

                    count++;
                }
            }
        }
    }

    return count;
}



bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) > count_sequences(opponent);
}



bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) < count_sequences(opponent);
}


bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) == count_sequences(opponent);
}



bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = BLANK;
    n_moves--;

    return true;
}



std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {

    return std::make_unique<FiveByFiveBoard>(*this);
}


std::vector<bgf::Move<char>>
FiveByFiveBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++) {

        for (int j = 0; j < 5; j++) {

            if (board[i][j] == BLANK) {

                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}
