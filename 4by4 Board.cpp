
#include "4by4 Board.h"

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, ' ') {
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin())
        return false;

    auto origin = move.get_origin();

    int from_x = origin->first;
    int from_y = origin->second;

    int to_x = move.get_x();
    int to_y = move.get_y();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y))
        return false;

    if (board[from_x][from_y] != move.get_symbol())
        return false;

    if (board[to_x][to_y] != ' ')
        return false;

    int row_diff = from_x - to_x;
    int col_diff = from_y - to_y;

    if (row_diff < 0) row_diff = -row_diff;
    if (col_diff < 0) col_diff = -col_diff;

    if (row_diff + col_diff != 1)
        return false;

    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = ' ';

    n_moves++;

    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            if (j + 2 < 4 &&
                board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol)
                return true;

            if (i + 2 < 4 &&
                board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol)
                return true;

            if (i + 2 < 4 && j + 2 < 4 &&
                board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol)
                return true;

            if (i + 2 < 4 && j - 2 >= 0 &&
                board[i][j] == symbol &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol)
                return true;
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}
