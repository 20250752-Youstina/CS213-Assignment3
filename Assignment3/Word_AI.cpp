
#include "Word_AI.h"
#include <vector>
#include <limits>
#include <random>
#include <algorithm>

// Constructor
WordAI::WordAI(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

// Minimax
int WordAI::minimax(const bgf::Board<char>& board,
    int depth,
    bool maximizing) const {

    char opponent = (symbol == '1') ? '2' : '1';

    bgf::Player<char> ai_probe("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent, bgf::PlayerType::HUMAN);

    // Check winning states
    if (board.is_win(ai_probe))
        return 10;

    if (board.is_win(opp_probe))
        return -10;

    if (board.is_draw(ai_probe))
        return 0;

    // Stop searching when depth reaches zero
    if (depth == 0)
        return 0;

    int best_score;

    if (maximizing)
        best_score = std::numeric_limits<int>::min();
    else
        best_score = std::numeric_limits<int>::max();

   

    auto sim = board.clone();

    for (int x = 0; x < board.get_rows(); ++x) {
        for (int y = 0; y < board.get_columns(); ++y) {
            for (char letter = 'A'; letter <= 'Z'; ++letter) {

                bgf::Move<char> move(x, y, letter);

                if (!sim->update_board(move))
                    continue;

                int score = minimax(*sim, depth - 1, !maximizing);

                if (maximizing)
                    best_score = std::max(best_score, score);
                else
                    best_score = std::min(best_score, score);

                sim->undo_move(move);
            }
        }
    }

    return best_score;
}

// Choose move
std::optional<bgf::Move<char>> WordAI::choose_move() {

    const bgf::Board<char>* board = get_board_ptr();

    if (board == nullptr)
        return std::nullopt;

    std::vector<bgf::Move<char>> best_moves;

    int best_score = std::numeric_limits<int>::min();

    for (int x = 0; x < board->get_rows(); ++x) {
        for (int y = 0; y < board->get_columns(); ++y) {
            for (char letter = 'A'; letter <= 'Z'; ++letter) {

                bgf::Move<char> move(x, y, letter);

                auto sim = board->clone();

                if (!sim->update_board(move))
                    continue;

                // If AI wins immediately
                if (sim->is_win(*this))
                    return move;

                // Check opponent's possible response
                int score = minimax(*sim, 1, false);

                if (score > best_score) {
                    best_score = score;
                    best_moves.clear();
                    best_moves.push_back(move);
                }
                else if (score == best_score) {
                    best_moves.push_back(move);
                }
            }
        }
    }

    if (best_moves.empty())
        return std::nullopt;

    // Randomly choose between equally good moves
    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<int> dist(
        0, static_cast<int>(best_moves.size()) - 1
    );

    return best_moves[dist(rng)];
}
