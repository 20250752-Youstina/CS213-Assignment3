

#include "4by4 Board.h"
#include <limits>
 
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
 
bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
 
    if (!move.has_origin()) {
        return false;
    }
 
    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
 
    int to_x = move.get_x();
    int to_y = move.get_y();
 
    if (!in_bounds(from_x, from_y) ||
        !in_bounds(to_x, to_y)) {
        return false;
    }
 
    char symbol = move.get_symbol();
 
    if (board[from_x][from_y] != symbol) {
        return false;
    }
 
    if (board[to_x][to_y] != ' ') {
        return false;
    }
 
    int row_difference = abs(from_x - to_x);
    int column_difference = abs(from_y - to_y);
 
    if (row_difference + column_difference != 1) {
        return false;
    }
 
    board[to_x][to_y] = symbol;
    board[from_x][from_y] = ' ';
 
    n_moves++;
 
    return true;
}
 
bool FourByFourBoard::check_rows(char symbol) const {
 
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 2; j++) {
 
            if (board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol) {
                return true;
            }
        }
    }
 
    return false;
}
 
bool FourByFourBoard::check_columns(char symbol) const {
 
    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 2; i++) {
 
            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol) {
                return true;
            }
        }
    }
 
    return false;
}
 
bool FourByFourBoard::check_diagonals(char symbol) const {
 
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
 
            if (board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol) {
                return true;
            }
        }
    }
 
    for (int i = 0; i < 2; i++) {
        for (int j = 2; j < 4; j++) {
 
            if (board[i][j] == symbol &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol) {
                return true;
            }
        }
    }
 
    return false;
}
 
bool FourByFourBoard::is_win(
    const bgf::Player<char>& player) const {
 
    char symbol = player.get_symbol();
 
    if (check_rows(symbol)) return true;
    if (check_columns(symbol)) return true;
    if (check_diagonals(symbol)) return true;
 
    return false;
}
 
bool FourByFourBoard::is_draw(
    const bgf::Player<char>& player) const {
 
    return false;
}
 
vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
 
    vector<bgf::Move<char>> moves;
 
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
 
            if (board[i][j] == symbol) {
 
                if (i > 0 && board[i - 1][j] == ' ') {
                    moves.push_back(
                        bgf::Move<char>(i - 1, j, symbol, i, j));
                }
 
                if (i < 3 && board[i + 1][j] == ' ') {
                    moves.push_back(
                        bgf::Move<char>(i + 1, j, symbol, i, j));
                }
 
                if (j > 0 && board[i][j - 1] == ' ') {
                    moves.push_back(
                        bgf::Move<char>(i, j - 1, symbol, i, j));
                }
 
                if (j < 3 && board[i][j + 1] == ' ') {
                    moves.push_back(
                        bgf::Move<char>(i, j + 1, symbol, i, j));
                }
            }
        }
    }
 
    return moves;
}
 
bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
 
    if (!move.has_origin()) {
        return false;
    }
 
    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
 
    int to_x = move.get_x();
    int to_y = move.get_y();
 
    if (!in_bounds(from_x, from_y) ||
        !in_bounds(to_x, to_y)) {
        return false;
    }
 
    char symbol = move.get_symbol();
 
    if (board[to_x][to_y] != symbol ||
        board[from_x][from_y] != ' ') {
        return false;
    }
 
    board[from_x][from_y] = symbol;
    board[to_x][to_y] = ' ';
 
    n_moves--;
 
    return true;
}
 
unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
 
    return make_unique<FourByFourBoard>(*this);
}
 
 
// Smart AI Player
// (class is declared in the header; its methods are defined here)
 
FourByFourAIPlayer::FourByFourAIPlayer(string name, char symbol)
    : bgf::Player<char>(
        name, symbol, bgf::PlayerType::AI) {
}
 
int FourByFourAIPlayer::evaluate_board(
    const bgf::Board<char>& currentBoard,
    char opponentSymbol) const {
 
    char aiSymbol = this->symbol;
 
    int score = 0;
 
    auto check_line = [&](int x, int y, int dx, int dy) {
 
        int aiCount = 0;
        int opponentCount = 0;
 
        for (int i = 0; i < 3; i++) {
 
            char cell = currentBoard.get_cell(
                x + i * dx,
                y + i * dy
            );
 
            if (cell == aiSymbol) {
                aiCount++;
            }
            else if (cell == opponentSymbol) {
                opponentCount++;
            }
        }
 
        if (aiCount == 3) score += 10000;
        else if (opponentCount == 3) score -= 10000;
        else if (aiCount == 2 && opponentCount == 0) score += 100;
        else if (aiCount == 1 && opponentCount == 0) score += 10;
        else if (opponentCount == 2 && aiCount == 0) score -= 120;
        else if (opponentCount == 1 && aiCount == 0) score -= 10;
    };
 
    // Horizontal lines
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 2; j++) {
            check_line(i, j, 0, 1);
        }
    }
 
    // Vertical lines
    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 2; i++) {
            check_line(i, j, 1, 0);
        }
    }
 
    // Diagonal lines
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            check_line(i, j, 1, 1);
        }
    }
 
    for (int i = 0; i < 2; i++) {
        for (int j = 2; j < 4; j++) {
            check_line(i, j, 1, -1);
        }
    }
 
    return score;
}
 
 
int FourByFourAIPlayer::minimax(
    bgf::Board<char>& currentBoard,
    const bgf::Player<char>& opponent,
    char currentSymbol,
    int depth) const {
 
    // *this is the AI player, 'opponent' is the other side
    char aiSymbol = this->symbol;
    char opponentSymbol = opponent.get_symbol();
 
    if (currentBoard.is_win(*this)) {
        return 10000 - depth;
    }
 
    if (currentBoard.is_win(opponent)) {
        return depth - 10000;
    }
 
    if (depth == 4) {
        return evaluate_board(
            currentBoard, opponentSymbol);
    }
 
    vector<bgf::Move<char>> moves =
        currentBoard.get_valid_moves(currentSymbol);
 
    if (moves.empty()) {
        return evaluate_board(
            currentBoard, opponentSymbol);
    }
 
    bool maximizing = (currentSymbol == aiSymbol);
 
    int bestScore = maximizing
        ? numeric_limits<int>::min()
        : numeric_limits<int>::max();
 
    for (const auto& move : moves) {
 
        unique_ptr<bgf::Board<char>> testBoard =
            currentBoard.clone();
 
        if (!testBoard) {
            continue;
        }
 
        if (!testBoard->update_board(move)) {
            continue;
        }
 
        char nextSymbol =
            (currentSymbol == aiSymbol)
            ? opponentSymbol
            : aiSymbol;
 
        int score = minimax(
            *testBoard,
            opponent,
            nextSymbol,
            depth + 1
        );
 
        if (maximizing) {
            bestScore = max(bestScore, score);
        }
        else {
            bestScore = min(bestScore, score);
        }
    }
 
    return bestScore;
}
 
 
optional<bgf::Move<char>> FourByFourAIPlayer::choose_move() {
 
    const bgf::Board<char>* currentBoard =
        this->get_board_ptr();
 
    if (!currentBoard) {
        return nullopt;
    }
 
    vector<bgf::Move<char>> moves =
        currentBoard->get_valid_moves(this->symbol);
 
    if (moves.empty()) {
        return nullopt;
    }
 
    char opponentSymbol =
        (this->symbol == 'X') ? 'O' : 'X';
 
    // Built once here and passed down to minimax
    bgf::Player<char> opponentPlayer(
        "Opponent", opponentSymbol, bgf::PlayerType::HUMAN);
 
    int bestScore = numeric_limits<int>::min();
 
    optional<bgf::Move<char>> bestMove;
 
    for (const auto& move : moves) {
 
        unique_ptr<bgf::Board<char>> testBoard =
            currentBoard->clone();
 
        if (!testBoard) {
            continue;
        }
 
        if (!testBoard->update_board(move)) {
            continue;
        }
 
        int score = minimax(
            *testBoard,
            opponentPlayer,
            opponentSymbol,
            1
        );
 
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
 
    return bestMove;
}



FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


array<shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players() {

    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        char symbol = (i == 0) ? 'X' : 'O';

        string label = (i == 0) ? "Player 1" : "Player 2";

        string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {

            players[i] = make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }

        else if (type == bgf::PlayerType::RANDOM) {

            players[i] = make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        else {

            players[i] = make_shared<FourByFourAIPlayer>(
                name, symbol
            );
        }
    }

    return players;
}


optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int from_x, from_y;
    int to_x, to_y;

    cout << player.get_name()
         << " (" << player.get_symbol() << ") turn\n";

    cout << "Enter the row and column of the piece you want to move: ";

    if (!(cin >> from_x >> from_y)) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return nullopt;
    }

    cout << "Enter the destination row and column: ";

    if (!(cin >> to_x >> to_y)) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return nullopt;
    }

    return bgf::Move<char>(
        to_x, to_y, player.get_symbol(), from_x, from_y
    );
}
