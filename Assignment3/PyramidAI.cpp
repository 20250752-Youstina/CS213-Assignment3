
#include "PyramidAI.h"
#include <limits>

using namespace std;


PyramidAIPlayer::PyramidAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}


int PyramidAIPlayer::minimax(
    bgf::Board<char>& board,
    const bgf::Player<char>& opponent,
    char currentSymbol,
    int depth) const {

    char ai = symbol;
    char other = opponent.get_symbol();

    if (board.is_win(*this))
        return 10 - depth;

    if (board.is_win(opponent))
        return depth - 10;

    auto moves = board.get_valid_moves(currentSymbol);

    if (moves.empty())
        return 0;

    bool maximizing = (currentSymbol == ai);

    int best = maximizing
        ? numeric_limits<int>::min()
        : numeric_limits<int>::max();

    bool foundMove = false;

    for (const auto& move : moves) {

        if (!board.update_board(move))
            continue;

        foundMove = true;

        char next = maximizing ? other : ai;

        int score = minimax(
            board, opponent, next, depth + 1
        );

        board.undo_move(move);

        if (maximizing)
            best = max(best, score);
        else
            best = min(best, score);
    }

    return foundMove ? best : 0;
}


optional<bgf::Move<char>>
PyramidAIPlayer::choose_move() {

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

    auto test = current->clone();

    if (!test)
        return nullopt;

    int best = numeric_limits<int>::min();
    optional<bgf::Move<char>> bestMove;

    for (const auto& move : moves) {

        if (!test->update_board(move))
            continue;

        int score = minimax(*test, opponent, other, 1);

        test->undo_move(move);

        if (score > best) {
            best = score;
            bestMove = move;
        }
    }

    return bestMove;
}
