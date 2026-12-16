
#include "FourByFourAI.h"
#include <algorithm>
#include <limits>

using namespace std;


FourByFourAIPlayer::FourByFourAIPlayer(
    string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}


int FourByFourAIPlayer::evaluate_board(
    const bgf::Board<char>& currentBoard,
    char opponentSymbol) const {

    int score = 0;

    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int x = 0; x < 4; x++) {
        for (int y = 0; y < 4; y++) {
            for (int d = 0; d < 4; d++) {

                int endX = x + 2 * dx[d];
                int endY = y + 2 * dy[d];

                if (endX < 0 || endX >= 4 ||
                    endY < 0 || endY >= 4)
                    continue;

                int aiCount = 0;
                int opponentCount = 0;

                for (int k = 0; k < 3; k++) {

                    char cell = currentBoard.get_cell(
                        x + k * dx[d],
                        y + k * dy[d]
                    );

                    if (cell == symbol)
                        aiCount++;

                    else if (cell == opponentSymbol)
                        opponentCount++;
                }

                if (aiCount == 3)
                    return 10000;

                if (opponentCount == 3)
                    return -10000;

                if (aiCount == 2 && opponentCount == 0)
                    score += 100;

                else if (aiCount == 1 && opponentCount == 0)
                    score += 10;

                if (opponentCount == 2 && aiCount == 0)
                    score -= 120;

                else if (opponentCount == 1 && aiCount == 0)
                    score -= 10;
            }
        }
    }

    return score;
}


int FourByFourAIPlayer::minimax(
    bgf::Board<char>& currentBoard,
    const bgf::Player<char>& opponent,
    char currentSymbol,
    int depth) const {

    if (currentBoard.is_win(*this))
        return 10000 - depth;

    if (currentBoard.is_win(opponent))
        return depth - 10000;

    if (depth == 4)
        return evaluate_board(
            currentBoard, opponent.get_symbol()
        );

    auto moves = currentBoard.get_valid_moves(currentSymbol);

    if (moves.empty())
        return evaluate_board(
            currentBoard, opponent.get_symbol()
        );

    bool maximizing = (currentSymbol == symbol);

    int best = maximizing
        ? numeric_limits<int>::min()
        : numeric_limits<int>::max();

    char nextSymbol = maximizing
        ? opponent.get_symbol()
        : symbol;

    bool foundMove = false;

    for (const auto& move : moves) {

        auto copy = currentBoard.clone();

        if (!copy || !copy->update_board(move))
            continue;

        foundMove = true;

        int score = minimax(
            *copy, opponent, nextSymbol, depth + 1
        );

        if (maximizing)
            best = max(best, score);
        else
            best = min(best, score);
    }

    return foundMove ? best : evaluate_board(
        currentBoard, opponent.get_symbol()
    );
}


optional<bgf::Move<char>>
FourByFourAIPlayer::choose_move() {

    const bgf::Board<char>* current = get_board_ptr();

    if (!current)
        return nullopt;

    auto moves = current->get_valid_moves(symbol);

    if (moves.empty())
        return nullopt;

    char other = (symbol == 'X') ? 'O' : 'X';

    bgf::Player<char> opponent(
        "Opponent", other, bgf::PlayerType::HUMAN
    );

    int best = numeric_limits<int>::min();

    optional<bgf::Move<char>> bestMove;

    for (const auto& move : moves) {

        auto copy = current->clone();

        if (!copy || !copy->update_board(move))
            continue;

        int score = minimax(*copy, opponent, other, 1);

        if (score > best) {
            best = score;
            bestMove = move;
        }
    }

    return bestMove;
}
