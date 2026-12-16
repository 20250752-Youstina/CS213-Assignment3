
#include "PyramidBoard.h"

using namespace std;

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, ' ') {

    board[0][0] = '#';
    board[0][1] = '#';
    board[0][3] = '#';
    board[0][4] = '#';

    board[1][0] = '#';
    board[1][4] = '#';
}


bool PyramidBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ')
        return false;

    if (s != 'X' && s != 'O')
        return false;

    board[x][y] = s;
    n_moves++;

    return true;
}


bool PyramidBoard::is_win(
    const bgf::Player<char>& player) const {

    char s = player.get_symbol();

    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int x = 0; x < 3; x++)
        for (int y = 0; y < 5; y++)
            for (int d = 0; d < 4; d++) {

                int endX = x + 2 * dx[d];
                int endY = y + 2 * dy[d];

                if (in_bounds(endX, endY) &&
                    board[x][y] == s &&
                    board[x + dx[d]][y + dy[d]] == s &&
                    board[endX][endY] == s)
                    return true;
            }

    return false;
}


bool PyramidBoard::is_draw(
    const bgf::Player<char>& player) const {

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 5; j++)
            if (board[i][j] == ' ')
                return false;

    return true;
}


vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 5; j++)
            if (board[i][j] == ' ')
                moves.push_back(bgf::Move<char>(i, j, symbol));

    return moves;
}


bool PyramidBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol())
        return false;

    board[x][y] = ' ';
    n_moves--;

    return true;
}


unique_ptr<bgf::Board<char>>
PyramidBoard::clone() const {

    return make_unique<PyramidBoard>(*this);
}
