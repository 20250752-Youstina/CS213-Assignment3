
#include "FiveByFive_AI.h"

#include <limits>
#include <algorithm>


 static int evaluate_board(const bgf::Board<char>& board, char symbol) {

    int my_count = 0;
    int opponent_count = 0;

    char opponent = (symbol == 'X') ? 'O' : 'X';

    int dx[] = { 0, 1, 1, -1 };
    int dy[] = { 1, 0, 1, 1 };

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            for (int d = 0; d < 4; d++) {

                int x2 = i + 2 * dx[d];
                int y2 = j + 2 * dy[d];

                if (!board.in_bounds(x2, y2))
                    continue;

                if (board.get_cell(i, j) == symbol &&
                    board.get_cell(i + dx[d], j + dy[d]) == symbol &&
                    board.get_cell(x2, y2) == symbol) {

                    my_count++;
                }

                if (board.get_cell(i, j) == opponent &&
                    board.get_cell(i + dx[d], j + dy[d]) == opponent &&
                    board.get_cell(x2, y2) == opponent) {

                    opponent_count++;
                }
            }
        }
    }

    return my_count - opponent_count;
}



FiveByFiveAI::FiveByFiveAI(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> FiveByFiveAI::choose_move() {

    const bgf::Board<char>* board = get_board_ptr();

    if (board == nullptr)
        return std::nullopt;

    char symbol = get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    auto moves = board->get_valid_moves(symbol);

    if (moves.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {

        auto simulated_board = board->clone();

        if (!simulated_board->update_board(move))
            continue;

        auto opponent_moves =
            simulated_board->get_valid_moves(opponent);

        int worst_score = std::numeric_limits<int>::max();

        if (opponent_moves.empty()) {

            worst_score = evaluate_board(*simulated_board, symbol);
        }
        else {

            for (const auto& opponent_move : opponent_moves) {

                auto response_board = simulated_board->clone();

                if (!response_board->update_board(opponent_move))
                    continue;

                int score = evaluate_board(*response_board, symbol);

                worst_score = std::min(worst_score, score);
            }
        }

        if (worst_score > best_score) {

            best_score = worst_score;
            best_move = move;
        }
    }

    return best_move;
}
