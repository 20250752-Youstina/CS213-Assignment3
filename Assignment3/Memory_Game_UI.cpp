#include "Memory_Game_UI.h"
#include "BoardGame_Framework.h"
MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3)
{
}
std::array<std::shared_ptr<bgf::Player<char>> , 2> MemoryConsoleUI::setup_players()
{
 std::array<std::shared_ptr<bgf::Player<char>> , 2> players;
 char symbols[2] = { 'X', 'O' };
 std::string labels[2] = { "player 1(X)" , "player 2(O)" };

 for (int i = 0;i < 2; ++i)
 {
	 std::string name = prompt_player_name(labels[i]);
	 bgf::PlayerType type = prompt_player_type(labels[i]);
	 if (type == bgf::PlayerType::RANDOM ||type ==bgf ::PlayerType::AI )
	 {
		 players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
	 }
	 else
	 {
		 players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
	 }
 }
 return players ;
}
std::optional<bgf::Move<char>>MemoryConsoleUI::get_human_move(const bgf::Player<char>& player)
{
	int row, col;
	std::cout << player.get_name() << " (" << player.get_symbol() << " ). Enter row and column (0 to 2): ";
	while (!(std::cin >> row >> col)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Please enter two integers for row and column: ";
	}
	while (row < 0 || row > 2 || col < 0 || col > 2) 
	{
		std::cout << "Invalid input. Row and column must be between 0 and 2. Please enter again: ";
		while (!(std::cin >> row >> col)) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input. Please enter two integers for row and column: ";
		}
	}
	return bgf::Move<char>(row, col	, player.get_symbol());
}
