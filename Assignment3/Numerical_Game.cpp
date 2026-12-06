#include "Numerical_Game.h"

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK)
{
}
bool NumericalBoard::update_board(const bgf::Move<int>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != BLANK)
        return false;

    if (number < 1 || number > 9)
        return false;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (board[i][j] == number)
                return false;
        }
    }

    board[x][y] = number;
    n_moves++;

    return true;
}
bool NumericalBoard::is_win(const bgf::Player<int>& player) const
{
    int playerSymbol = player.get_symbol();

    auto check_line = [&](int x1, int y1,
        int x2, int y2,
        int x3, int y3)
        {
            int a = board[x1][y1];
            int b = board[x2][y2];
            int c = board[x3][y3];

            if (a == BLANK || b == BLANK || c == BLANK)
                return false;

            if (a % 2 != (playerSymbol == 1 ? 1 : 0) ||
                b % 2 != (playerSymbol == 1 ? 1 : 0) ||
                c % 2 != (playerSymbol == 1 ? 1 : 0))
                return false;

            return (a + b + c == 15);
        };

 
    for (int i = 0; i < 3; i++)
    {
        if (check_line(i, 0, i, 1, i, 2))
            return true;
    }


    for (int j = 0; j < 3; j++)
    {
        if (check_line(0, j, 1, j, 2, j))
            return true;
    }

    
    if (check_line(0, 0, 1, 1, 2, 2))
        return true;

    if (check_line(0, 2, 1, 1, 2, 0))
        return true;

    return false;
}
bool NumericalBoard::is_draw(const bgf::Player<int>& player) const
{
    return n_moves == 9 && !is_win(player);
}
bool NumericalBoard::undo_move(const bgf::Move<int>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    n_moves--;

    return true;
}
std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const
{
    return std::make_unique<NumericalBoard>(*this);
}
std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const
{
    std::vector<bgf::Move<int>> moves;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (board[i][j] == BLANK)
            {
                for (int number = 1; number <= 9; number++)
                {
                    if (symbol == 1 && number % 2 == 1)
                    {
                        bool used = false;

                        for (int r = 0; r < rows; r++)
                        {
                            for (int c = 0; c < columns; c++)
                            {
                                if (board[r][c] == number)
                                    used = true;
                            }
                        }

                        if (!used)
                            moves.push_back(bgf::Move<int>(i, j, number));
                    }

                    else if (symbol == 2 && number % 2 == 0)
                    {
                        bool used = false;

                        for (int r = 0; r < rows; r++)
                        {
                            for (int c = 0; c < columns; c++)
                            {
                                if (board[r][c] == number)
                                    used = true;
                            }
                        }

                        if (!used)
                            moves.push_back(bgf::Move<int>(i, j, number));
                    }
                }
            }
        }
    }

    return moves;
}