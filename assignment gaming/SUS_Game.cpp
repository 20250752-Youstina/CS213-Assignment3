#include "SUS_Game.h"
#include <iostream>
#include <cctype>
#include <limits>
#include<stdexcept>
namespace {
	char to_upper_char(char ch) {
		return static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
	}
}
SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK)
{}
void SUSBoard::set_first_player_symbol(char sym)
{
	char upper = to_upper_char(sym);
	if (upper == 'S' || upper == 'U')
	{
		first_player_symbol = upper;
	}
	else
	{
		throw std::invalid_argument("Invalid symbol. Must be 'S' or 'U'.");
	}
}
char SUSBoard::get_cell_value(int x, int y) const
{
	if (!in_bounds(x, y))
	{
		return BLANK;
	}
	return board[x][y];
}
int SUSBoard::count_new_sus(int x, int y, char sym)const
{
	int gain = 0;
	if (board[x][0] == 'S' && board[x][1] == 'U' && board[x][2] == 'S')
	{
		if ((y == 0 && sym == 'S') || (y == 1 && sym == 'U') || (y == 2 && sym == 'S'))
		{
			++gain;
		}
	}
	if (board[0][y] == 'S' && board[1][y] == 'U' && board[2][y] == 'S')
	{
		if ((x == 0 && sym == 'S') || (x == 1 && sym == 'U') || (x == 2 && sym == 'S'))
		{
			++gain;
		}
	}
	if (x == y && board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
	{

		++gain;
	}
	if (x + y == 2 && board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
	{

		++gain;
	}
	return gain;
}
int SUSBoard::preview_gain(int x, int y, char sym) const
{
	char upper = to_upper_char(sym);
	if (!in_bounds(x, y) || board[x][y] != BLANK || (upper != 'S' && upper != 'U'))
	{
		return 0;
	}
	auto temp = board;
	temp[x][y] = upper;
	int gained = 0;
	if (temp[x][0] == 'S' && temp[x][1] == 'U' && temp[x][2] == 'S')
	{
		if ((y == 0 && upper == 'S') || (y == 1 && upper == 'U') || (y == 2 && upper == 'S'))
		{
			++gained;
		}
	}
	if (temp[0][y] == 'S' && temp[1][y] == 'U' && temp[2][y] == 'S')
	{
		if ((x == 0 && upper == 'S') || (x == 1 && upper == 'U') || (x == 2 && upper == 'S'))
		{
			++gained;
		}
	}
	if (x == y && temp[0][0] == 'S' && temp[1][1] == 'U' && temp[2][2] == 'S')
	{
		++gained;
	}
	if (x + y == 2 && temp[0][2] == 'S' && temp[1][1] == 'U' && temp[2][0] == 'S')
	{
		++gained;
	}
	return gained;
}
bool SUSBoard::update_board(const bgf::Move<char>&move)
{
	int x = move.get_x();
	int y = move.get_y();
	char sym = to_upper_char(move.get_symbol());
	if (!in_bounds(x, y) || board[x][y] != BLANK || (sym != 'S' && sym != 'U'))
	{
		return false;
	}
	board[x][y] = sym;
	int gained = count_new_sus(x, y, sym);
	if (n_moves % 2 == 0)
	{
		score_first += gained;
	}
	else
	{
		score_second += gained;
	}
	++n_moves;
	return true;
}
bool SUSBoard::is_win(const bgf::Player<char>&player) const
{
	if (n_moves < 9 || score_first == score_second)
	{
		return false;
	}
	bool is_p1 = (to_upper_char(player.get_symbol()) == first_player_symbol);
	if (is_p1)
	{
		return score_first > score_second;
	}
	return score_second > score_first;
}
bool SUSBoard::is_lose(const bgf::Player<char>& player) const
{
	if (n_moves < 9 || score_first == score_second)
	{
		return false;
	}
	bool is_p1 = (to_upper_char(player.get_symbol()) == first_player_symbol);
	if (is_p1)
	{
		return score_first < score_second;
	}
	return score_second < score_first;
}
bool SUSBoard::is_draw(const bgf::Player<char>&player) const
{
	return n_moves == 9 && score_first == score_second;
}
std::vector<bgf::Move<char>>SUSBoard::get_valid_moves(char symbol) const
{
	std::vector<bgf::Move<char>> moves;
	char chosen = to_upper_char(symbol);
	if (chosen != 'S' && chosen != 'U')
	{
		chosen = 'S';
	}
	for (int i = 0; i < 3; ++i)
	{
		for (int j = 0; j < 3; ++j)
		{
			if (board[i][j] == BLANK)
			{
				moves.emplace_back(i, j, chosen);
			}
		}
	}
	return moves;
}
SUSSmartAIPlayer::SUSSmartAIPlayer(const std::string& name, char symbol, const SUSBoard* board)
	: bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
	sus_board(board) {
}

int SUSSmartAIPlayer::evaluate_move(int r, int c) const {
	char my_letter = to_upper_char(get_symbol());
	char opp_letter = (my_letter == 'S') ? 'U' : 'S';
	int my_gain = sus_board->preview_gain(r, c, my_letter);
	int score = my_gain * 100;
	if (r == 1 && c == 1) {
		score += 10;
	}
	else if ((r == 0 || r == 2) && (c == 0 || c == 2)) {
		score += 5;
	}
	int max_opp_gain = 0;
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) {
			if ((i == r && j == c) || sus_board->get_cell_value(i, j) != ' ') {
				continue;
			}
			int opp_gain = sus_board->preview_gain(i, j, opp_letter);
			if (opp_gain > max_opp_gain) {
				max_opp_gain = opp_gain;
			}
		}
	}

	score -= max_opp_gain * 50;
	return score;
}
std::optional<bgf::Move<char>> SUSSmartAIPlayer::choose_move() {
	if (!sus_board) {
		return std::nullopt;
	}

	bool found = false;
	int best_score = std::numeric_limits<int>::min();
	char my_letter = to_upper_char(get_symbol());
	bgf::Move<char> best_move(0, 0, my_letter);

	for (int r = 0; r < 3; ++r) {
		for (int c = 0; c < 3; ++c) {
			if (sus_board->get_cell_value(r, c) != ' ') {
				continue;
			}

			int val = evaluate_move(r, c);
			if (!found || val > best_score) {
				found = true;
				best_score = val;
				best_move = bgf::Move<char>(r, c, my_letter);
			}
		}
	}

	if (!found) {
		return std::nullopt;
	}
	return best_move;
}
SUSConsoleUI::SUSConsoleUI(SUSBoard * board) :bgf::ConsoleUI<char>(3), board_ref(board)
{
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players()
{
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	char p1_sym = ' ';
	while (p1_sym != 'S' && p1_sym != 'U')
	{
		std::cout << "choose fixed letter for player1 (S or U): ";
		if (!(std::cin >> p1_sym))
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			continue;
		}
		p1_sym = to_upper_char(p1_sym);
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	char p2_sym = (p1_sym == 'S') ? 'U' : 'S';
	std::cout << "playr 1 uses '" << p1_sym << "' and player 2 uses '" << p2_sym << "'.\n\n";
	if (board_ref)
	{
		board_ref->set_first_player_symbol(p1_sym);
	}
	char symbols[2] = { p1_sym, p2_sym };
	std::string labels[2] = { std::string("player 1 (") + p1_sym + ")", std::string("player 2 (") + p2_sym + ")" };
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
			players[i] = std::make_shared<SUSSmartAIPlayer>(name + "Smart AI", symbols[i], board_ref);
		}
		else
		{
			players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
		}
	}
	return players;
}
std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>&player)
{
	int row = -1, col = -1;
	std::cout << player.get_name() << " (" << player.get_symbol() << "). Enter row (0 to 2) and column (0 to 2): ";

	if (!(std::cin >> row >> col)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return std::nullopt;
	}
	return bgf::Move<char>(row, col, player.get_symbol());
}/*
int main()
{
	auto board = std::make_shared<SUSBoard>();
	auto ui = std::make_shared<SUSConsoleUI>(board.get());
	auto players = ui->setup_players();
	bgf::GameEngine<char> engine(board, players, ui);
	engine.run();
	if (board->get_score_first() > board->get_score_second())
	{
		std::cout << players[0]->get_name() << " is the winner!\n";
	}
	else if (board->get_score_second() > board->get_score_first())
	{
		std::cout << players[1]->get_name() << " is the winner!\n";
	}
	else
	{
		std::cout << "The game is a draw!\n";
	}
	std::cout << "\nfinal score-> " << players[0]->get_name() << " : " << board->get_score_first() << "|" << players[1]->get_name() << " : " << board->get_score_second() << "\n";
	return 0;
}*/
