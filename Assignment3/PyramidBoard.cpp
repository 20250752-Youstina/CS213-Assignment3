
#include "PyramidBoard.h"
#include <limits>
#include <iostream>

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

    if (!in_bounds(x, y)) return false;

    if (board[x][y] != ' ') return false;

    char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O') return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool PyramidBoard::check_rows(char symbol) const {

    if (board[1][1] == symbol &&
        board[1][2] == symbol &&
        board[1][3] == symbol) {
        return true;
    }

    for (int j = 0; j < 3; j++) {

        if (board[2][j] == symbol &&
            board[2][j + 1] == symbol &&
            board[2][j + 2] == symbol) {
            return true;
        }
    }

    return false;
}

bool PyramidBoard::check_columns(char symbol) const {

    if (board[0][2] == symbol &&
        board[1][2] == symbol &&
        board[2][2] == symbol) {
        return true;
    }

    return false;
}

bool PyramidBoard::check_diagonals(char symbol) const {

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return true;
    }

    if (board[0][2] == symbol &&
        board[1][3] == symbol &&
        board[2][4] == symbol) {
        return true;
    }

    return false;
}

bool PyramidBoard::is_win(
    const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();

    if (check_rows(symbol)) return true;
    if (check_columns(symbol)) return true;
    if (check_diagonals(symbol)) return true;

    return false;
}

bool PyramidBoard::is_draw(
    const bgf::Player<char>& player) const {

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {

            if (board[i][j] == ' ') {
                return false;
            }
        }
    }

    return true;
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {

            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y)) return false;

    if (board[x][y] != move.get_symbol()) return false;

    board[x][y] = ' ';
    n_moves--;

    return true;
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {

    return make_unique<PyramidBoard>(*this);
}


class PyramidAIPlayer : public bgf::Player<char> {

private:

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
            return 10 - depth;
        }

        if (currentBoard.is_win(opponentPlayer)) {
            return depth - 10;
        }

        vector<bgf::Move<char>> moves =
            currentBoard.get_valid_moves(currentSymbol);

        if (moves.empty()) {
            return 0;
        }

        bool maximizing = (currentSymbol == aiSymbol);

        int bestScore;

        if (maximizing) {
            bestScore = numeric_limits<int>::min();
        }
        else {
            bestScore = numeric_limits<int>::max();
        }

        for (const auto& move : moves) {

            if (!currentBoard.update_board(move)) {
                continue;
            }

            char nextSymbol;

            if (currentSymbol == aiSymbol) {
                nextSymbol = opponentSymbol;
            }
            else {
                nextSymbol = aiSymbol;
            }

            int score = minimax(
                currentBoard,
                nextSymbol,
                aiSymbol,
                opponentSymbol,
                depth + 1
            );

            currentBoard.undo_move(move);

            if (maximizing) {
                if (score > bestScore) {
                    bestScore = score;
                }
            }
            else {
                if (score < bestScore) {
                    bestScore = score;
                }
            }
        }

        return bestScore;
    }

public:

    PyramidAIPlayer(string name, char symbol)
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

        char opponentSymbol;

        if (this->symbol == 'X') {
            opponentSymbol = 'O';
        }
        else {
            opponentSymbol = 'X';
        }

        int bestScore = numeric_limits<int>::min();

        optional<bgf::Move<char>> bestMove;

        for (const auto& move : moves) {

            unique_ptr<bgf::Board<char>> testBoard =
                currentBoard->clone();

            if (!testBoard) {
                return nullopt;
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
PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<PyramidAIPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row (0-2) and column (0-4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Row 0-2, column 0-4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}