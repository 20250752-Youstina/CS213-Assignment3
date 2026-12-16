
#include "4by4 Board.h"
#include <cstdlib>

using namespace std;


FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, ' ') {

    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}


bool FourByFourBoard::update_board(
    const bgf::Move<char>& move) {

    if (!move.has_origin())
        return false;

    int x = move.get_x();
    int y = move.get_y();

    int fromX = move.get_from_x().value();
    int fromY = move.get_from_y().value();

    char s = move.get_symbol();

    if (!in_bounds(x, y) || !in_bounds(fromX, fromY))
        return false;

    if (board[fromX][fromY] != s || board[x][y] != ' ')
        return false;

    if (abs(x - fromX) + abs(y - fromY) != 1)
        return false;

    board[fromX][fromY] = ' ';
    board[x][y] = s;

    n_moves++;

    return true;
}


bool FourByFourBoard::is_win(
    const bgf::Player<char>& player) const {

    char s = player.get_symbol();

    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int x = 0; x < 4; x++)
        for (int y = 0; y < 4; y++)
            for (int d = 0; d < 4; d++) {

                int endX = x + 2 * dx[d];
                int endY = y + 2 * dy[d];

                if (in_bounds(endX, endY) &&
                    board[x][y] == s &&
                    board[x + dx[d]][y + dy[d]] == s &&
                    board[endX][endY] == s) {

                    return true;
                }
            }

    return false;
}


bool FourByFourBoard::is_draw(
    const bgf::Player<char>& player) const {

    return false;
}


vector<bgf::Move<char>>
FourByFourBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            if (board[i][j] != symbol)
                continue;

            for (int d = 0; d < 4; d++) {

                int x = i + dx[d];
                int y = j + dy[d];

                if (in_bounds(x, y) && board[x][y] == ' ') {

                    moves.push_back(
                        bgf::Move<char>(x, y, symbol, i, j)
                    );
                }
            }
        }
    }

    return moves;
}


bool FourByFourBoard::undo_move(
    const bgf::Move<char>& move) {

    if (!move.has_origin())
        return false;

    int x = move.get_x();
    int y = move.get_y();

    int fromX = move.get_from_x().value();
    int fromY = move.get_from_y().value();

    char s = move.get_symbol();

    if (!in_bounds(x, y) || !in_bounds(fromX, fromY))
        return false;

    if (board[x][y] != s || board[fromX][fromY] != ' ')
        return false;

    board[x][y] = ' ';
    board[fromX][fromY] = s;

    n_moves--;

    return true;
}


unique_ptr<bgf::Board<char>>
FourByFourBoard::clone() const {

    return make_unique<FourByFourBoard>(*this);
}
