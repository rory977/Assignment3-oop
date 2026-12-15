#include "SUS.h"
#include <iostream>
using namespace std;

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK), s_score(0), u_score(0)
{
}

int SUSBoard::count_sus() const
{
       int cnt = 0;
       for (int i = 0; i < 3; i++)
       {
              if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
              {
                     cnt++;
              }
       }
       for (int j = 0; j < 3; j++)
       {
              if (board[0][j] == 'S' && board[1][j] == 'U' && board[2][j] == 'S')
              {
                     cnt++;
              }
       }

       if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
       {
              cnt++;
       }
       if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
       {
              cnt++;
       }
       return cnt;
}

bool SUSBoard::update_board(const bgf::Move<char> &move)
{
       int x = move.get_x();
       int y = move.get_y();
       char symbol = move.get_symbol();
       if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != BLANK)
       {
              return false;
       }
       if (move.get_symbol() != 'S' && move.get_symbol() != 'U')
       {
              return false;
       }

       int before = count_sus();
       board[x][y] = symbol;
       int after = count_sus();
       int gained = after - before;

       if (symbol == 'S')
       {
              s_score += gained;
       }
       else
       {
              u_score += gained;
       }
       ++n_moves;
       return true;
}

bool SUSBoard::is_win(const bgf::Player<char> &player) const
{
       for (int i = 0; i < 3; i++)
       {
              for (int j = 0; j < 3; j++)
              {
                     if (board[i][j] == BLANK)
                     {
                            return false;
                     }
              }
       }
       char symbol = player.get_symbol();
       if (symbol == 'S')
       {
              return s_score > u_score;
       }
       else if (symbol == 'U')
       {
              return u_score > s_score;
       }
       return false;
}
bool SUSBoard::is_lose(const bgf::Player<char> &player) const
{
       for (int i = 0; i < 3; i++)
       {
              for (int j = 0; j < 3; j++)
              {
                     if (board[i][j] == BLANK)
                     {
                            return false;
                     }
              }
       }
       char symbol = player.get_symbol();
       if (symbol == 'S')
       {
              return s_score < u_score;
       }
       else if (symbol == 'U')
       {
              return u_score < s_score;
       }
       return false;
}

bool SUSBoard::is_draw(const bgf::Player<char> &player) const
{
       for (int i = 0; i < 3; i++)
       {
              for (int j = 0; j < 3; j++)
              {
                     if (board[i][j] == BLANK)
                     {
                            return false;
                     }
              }
       }
       return s_score == u_score;
}
std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const
{
       std::vector<bgf::Move<char>> valid_moves;
       for (int i = 0; i < 3; i++)
       {
              for (int j = 0; j < 3; j++)
              {
                     if (board[i][j] == BLANK)
                     {
                            valid_moves.push_back(bgf::Move<char>(i, j, symbol));
                     }
              }
       }
       return valid_moves;
}

SUSConsoleUI::SUSConsoleUI() {}
array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players()
{

       auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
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
                     return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
              }
              return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
       };

       cout << "Player 1 = S\nPlayer 2 = U\n"
            << endl;
       return {
           create_player("Player 1", 'S'),
           create_player("Player 2", 'U')};
}

optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char> &player)
{
       int x, y;
       cout << player.get_name() << " (" << player.get_symbol() << ") - Enter your row and column (0-2): ";
       cin >> x >> y;
       if (x < 0 || x > 2 || y < 0 || y > 2)
              return nullopt;

       return bgf::Move<char>(x, y, player.get_symbol());
}