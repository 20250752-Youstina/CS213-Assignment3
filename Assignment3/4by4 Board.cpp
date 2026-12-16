
#include "4by4 Board.h"
#include <limits>
#include <iostream>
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

class FourByFourAIPlayer : public bgf::Player<char> {

private:

    int evaluate_board(
        const bgf::Board<char>& currentBoard,
        char aiSymbol,
        char opponentSymbol) {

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


    int minimax(
        bgf::Board<char>& currentBoard,
        char currentSymbol,
        char aiSymbol,
        char opponentSymbol,
        int depth) {

        bgf::Player<char> aiPlayer(
            "AI", aiSymbol, bgf::PlayerType::HUMAN);

        bgf::Player<char> opponentPlayer(
            "Opponent", opponentSymbol, bgf::PlayerType::HUMAN);

        if (currentBoard.is_win(aiPlayer)) {
            return 10000 - depth;
        }

        if (currentBoard.is_win(opponentPlayer)) {
            return depth - 10000;
        }

        if (depth == 4) {
            return evaluate_board(
                currentBoard, aiSymbol, opponentSymbol);
        }

        vector<bgf::Move<char>> moves =
            currentBoard.get_valid_moves(currentSymbol);

        if (moves.empty()) {
            return evaluate_board(
                currentBoard, aiSymbol, opponentSymbol);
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
                nextSymbol,
                aiSymbol,
                opponentSymbol,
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


public:

    FourByFourAIPlayer(string name, char symbol)
        : bgf::Player<char>(
            name, symbol, bgf::PlayerType::AI) {
    }

    optional<bgf::Move<char>> choose_move() override {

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
                opponentSymbol,
                this->symbol,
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
};
FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourByFourAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from-row from-col to-row to-col (0 to 3): ";

    while (!(std::cin >> fx >> fy >> tx >> ty) ||
        fx < 0 || fx > 3 || fy < 0 || fy > 3 ||
        tx < 0 || tx > 3 || ty < 0 || ty > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 4 numbers between 0 and 3: ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}