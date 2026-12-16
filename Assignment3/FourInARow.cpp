#include "FourInARow_Game.h"
#include <cctype>
#include <iostream>
#include <limits>
#include <memory>
namespace {
	char to_upper_char(char ch) {
		return static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
	}
}
FourInARowBoard::FourInARowBoard() : bgf::Board<char>(rows, cols, BLANK)
{
}
int FourInARowBoard::lowest_empty_row(int col) const
{
	if (col<0||col>=cols)
	{
		return -1 ;
	}
	for (int r = rows - 1; r >= 0; --r)
	{
		if (board[r][col] == BLANK)
		{
			return r;
		}
	}
	return -1;
}
char FourInARowBoard::get_cell_value(int r, int c) const
{
	if (!in_bounds(r, c))
	{
		return BLANK;
	}
	return board[r][c];
}
bool FourInARowBoard::has_four_inarow(char sym)const
{
	for (int r = 0;r < rows;++r)
	{
		for (int c = 0;c <= cols - 4;++c)
		{
			if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym && board[r][c + 3] == sym)
			{
				return true;
			}
		}
	}
	for (int r = 0;r <=rows-4;++r)
	{
		for (int c=0;c < cols ;++c)
		{
			if (board[r][c] == sym && board[r +1][c ] == sym && board[r +2][c ] == sym && board[r+3][c] == sym)
			{
				return true;
			}
		}
	}
	for (int r = 0;r <= rows - 4;++r)
	{
		for (int c = 0;c <= cols - 4;++c)
		{
			if (board[r][c] == sym && board[r + 1][c+1] == sym && board[r + 2][c+2] == sym && board[r + 3][c+3] == sym)
			{
				return true;
			}
		}
	}
	for (int r = 3;r < rows ;++r)
	{
		for (int c = 0;c <= cols - 4;++c)
		{
			if (board[r][c] == sym && board[r - 1][c+1] == sym && board[r - 2][c+2] == sym && board[r - 3][c+3] == sym)
			{
				return true;
			}
		}
	}
	return false;
}
bool FourInARowBoard::would_win(int col, char sym) const
{
	int target_row = lowest_empty_row(col);
	if (target_row == -1)
	{
		return false;
	}
	auto temp_board = board;
	temp_board[target_row][col] = sym;
	for (int r = 0;r < rows;++r)
	{
		for (int c = 0;c <= cols - 4;++c)
		{
			if (temp_board[r][c] == sym && temp_board[r][c + 1] == sym && temp_board[r][c + 2] == sym && temp_board[r][c + 3] == sym)
			{
				return true;
			}
		}
	}
	for (int r = 0;r <= rows - 4;++r)
	{
		for (int c = 0;c < cols;++c)
		{
			if (temp_board[r][c] == sym && temp_board[r + 1][c] == sym && temp_board[r + 2][c] == sym && temp_board[r + 3][c] == sym)
			{
				return true;
			}
		}
	}
	for (int r = 0;r <= rows - 4;++r)
	{
		for (int c = 0;c <= cols - 4;++c)
		{
			if (temp_board[r][c] == sym && temp_board[r + 1][c + 1] == sym && temp_board[r + 2][c + 2] == sym && temp_board[r + 3][c + 3] == sym)
			{
				return true;
			}
		}
	}
	for (int r = 3;r < rows ;++r)
	{
		for (int c = 0;c <= cols - 4;++c)
		{
			if (temp_board[r][c] == sym && temp_board[r - 1][c + 1] == sym && temp_board[r - 2][c + 2] == sym && temp_board[r - 3][c + 3] == sym)
			{
				return true;
			}
		}
	}
	return false;
	
}
bool FourInARowBoard::update_board(const bgf::Move<char>& move)
{
	int col = move.get_y();
	char sym = to_upper_char(move.get_symbol());
	if (sym != 'X' && sym != 'O')
	{
		return false;
	}
	int target_row = lowest_empty_row(col);
	if (target_row == -1)
	{
		return false;
	}
	board[target_row][col] = sym;
	++n_moves;
	return true;
}
bool FourInARowBoard::is_win(const bgf::Player<char>& player) const
{
	return has_four_inarow(to_upper_char(player.get_symbol()));
}
bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const
{
	return	n_moves == rows * cols && !is_win(player);
}
std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const
{
	std::vector<bgf::Move<char>> moves;
	char sym = to_upper_char(symbol);
	for (int col = 0; col < cols; ++col)
	{
		int r = lowest_empty_row(col);
			if (r != -1)
			{
				moves.emplace_back(r, col, sym);
			}
	}
	return moves;
}
FourInARowSmartAIPlayer::FourInARowSmartAIPlayer(const std::string& name, char symbol, const FourInARowBoard* board)
	: bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
	game_board(board) {}
int FourInARowSmartAIPlayer::evaluate_column(int col) const {
	char my_sym = to_upper_char(get_symbol());
	char opp_sym = (my_sym == 'X') ? 'O' : 'X';
	if (game_board->would_win(col, my_sym)) {
		return 1000;
	}
	if (game_board->would_win(col, opp_sym)) {
		return 500;
	}
	int dist = (col >= 3) ? (col - 3) : (3 - col);
	return 30 - (dist * 5);
}
std::optional<bgf::Move<char>> FourInARowSmartAIPlayer::choose_move() {
	if (!game_board) {
		return std::nullopt;
	}

	bool found = false;
	int best_score = std::numeric_limits<int>::min();
	int best_row = -1;
	int best_col = -1;
	char my_sym = to_upper_char(get_symbol());

	for (int col = 0; col < 7; ++col) {
		int row = game_board->lowest_empty_row(col);
		if (row == -1) {
			continue;
		}

		int score = evaluate_column(col);
		if (!found || score > best_score) {
			found = true;
			best_score = score;
			best_row = row;
			best_col = col;
		}
	}

	if (!found) {
		return std::nullopt;
	}
	return bgf::Move<char>(best_row, best_col, my_sym);
}
FourInARowConsoleUI::FourInARowConsoleUI(const FourInARowBoard* board)
	: bgf::ConsoleUI<char>(3), board_ref(board)
    {}
std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players()
{
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[2] = { 'X', 'O' };
	std::string labels[2] = { "player 1 (X)", "player 2 (O)" };
	for (int i = 0; i < 2; ++i)
	{
		std::string name = prompt_player_name(labels[i]);
		bgf::PlayerType type = prompt_player_type(labels[i]);
		if (type == bgf::PlayerType::RANDOM)
		{
			players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
		}
		else if (type == bgf::PlayerType::AI)
		{
			players[i] = std::make_shared<FourInARowSmartAIPlayer>(name + " Smart AI", symbols[i], board_ref);
		}
		else
		{
			players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
		}
	}
	return players;
}
std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player)
{
	int col = -1;
	std::cout << player.get_name() << " (" << player.get_symbol() << "), enter column (0-6): ";
	if (!(std::cin >> col))
	{
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return std::nullopt;
	}
	int row = board_ref ? board_ref->lowest_empty_row(col) : 0;
	if (row == -1)
	{
		return std::nullopt;
	}
	return bgf::Move<char>(row, col, player.get_symbol());
}

//int main()
//{
//	auto board = std::make_shared<FourInARowBoard>();
//	auto ui = std::make_shared<FourInARowConsoleUI>(board.get());
//	auto players = ui->setup_players();
//	bgf::GameEngine<char> engine(board, players, ui);
//	engine.run();
//	return 0;
//}


	