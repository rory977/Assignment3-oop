#include "Numerical Tic-Tac-Toe.h"

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0)
{
}
bool NumericalBoard::update_board(const bgf::Move<int> &move)
{
       int x = move.get_x();
       int y = move.get_y();
       int number = move.get_symbol();

       if (!in_bounds(x, y) || board[x][y] != 0)
              return false;

       if (number < 1 || number > 9)
              return false;

       for (int i = 0; i < 3; i++)
              for (int j = 0; j < 3; j++)
                     if (board[i][j] == number)
                            return false;

       bool player1_turn = (n_moves % 2 == 0);
       bool number_is_odd = (number % 2 == 1);
       if (player1_turn != number_is_odd)
              return false;

       board[x][y] = number;
       n_moves++;
       return true;
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const
{
       std::vector<bgf::Move<int>> moves;

       for (int x = 0; x < 3; x++)
       {
              for (int y = 0; y < 3; y++)
              {
                     for (int n = 1; n <= 9; n++)
                     {
                            bool used = false;
                            for (int i = 0; i < 3; i++)
                                   for (int j = 0; j < 3; j++)
                                          if (board[i][j] == n)
                                                 used = true;

                            if (board[x][y] == 0 && n % 2 == symbol % 2 && !used)
                                   moves.emplace_back(x, y, n);
                     }
              }
       }
       return moves;
}

bool NumericalBoard::is_win(const bgf::Player<int> &player) const
{
       int s = player.get_symbol();

       for (int i = 0; i < 3; i++)
       {
              if ((board[i][0] + board[i][1] + board[i][2] == 15 && board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK) || (board[0][i] + board[1][i] + board[2][i] == 15 && board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK))
              {
                     return true;
              }
       }

       if ((board[0][0] + board[1][1] + board[2][2] == 15 && board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK) || (board[0][2] + board[1][1] + board[2][0] == 15 && board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK))
       {
              return true;
       }
       return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int> &player) const
{
       if (n_moves == 9 && !is_win(player))
       {
              return true;
       }
       return false;
}
NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3)
{
}

std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalConsoleUI::setup_players()
{
       auto create_player = [this](const std::string &label, int symbol) -> std::shared_ptr<bgf::Player<int>>
       {
              std::string name = prompt_player_name(label);
              bgf::PlayerType type = prompt_player_type(label);
              while (type == bgf::PlayerType::AI)
              {
                     display_message("Smart AI is not supported . Please choose Human or Random Computer.");
                     type = prompt_player_type(label);
              }
              if (type == bgf::PlayerType::RANDOM)
              {
                     return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
              }
              return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
       };
       return {

           create_player("Player 1 (Odd)", 1),
           create_player("Player 2 (Even)", 2)};
}
std::optional<bgf::Move<int>>
NumericalConsoleUI::get_human_move(const bgf::Player<int> &player)
{

       int x, y, number;
       std::cout << "\n"
                 << player.get_name() << " , enter row column and number: ";
       while (!(std::cin >> x >> y >> number) || x < 0 || x > 2 || y < 0 || y > 2 || number < 1 || number > 9)
       {
              std::cin.clear();
              std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
              std::cout << "Invalid input. Please enter row, column(0-2), and number (1-9): ";
       }
       return bgf::Move<int>(x, y, number);
}
