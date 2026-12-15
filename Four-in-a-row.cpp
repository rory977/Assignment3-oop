#include "Four-in-a-row.h"
#include <iostream>
using namespace std;

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK)
{
}

bool FourInARowBoard::update_board(const bgf::Move<char> &move)
{
       int col = move.get_y();
       char symbol = move.get_symbol();

       if (col < 0 || col >= COLS)
       {
              return false;
       }

       int lowest_row = -1;
       for (int i = ROWS - 1; i >= 0; --i)
       {
              if (board[i][col] == BLANK)
              {
                     lowest_row = i;
                     break;
              }
       }

       if (lowest_row == -1)
       {
              return false;
       }

       board[lowest_row][col] = symbol;
       ++n_moves;
       return true;
}

bool FourInARowBoard::is_win(const bgf::Player<char> &player) const
{
       char s = player.get_symbol();

       if (s == BLANK)
       {
              return false;
       }

       for (int i = 0; i < ROWS; ++i)
       {
              for (int j = 0; j < COLS; ++j)
              {
                     if (board[i][j] == s)
                     {
                            if (j <= COLS - 4 &&
                                board[i][j + 1] == s &&
                                board[i][j + 2] == s &&
                                board[i][j + 3] == s)
                            {
                                   return true;
                            }

                            if (i <= ROWS - 4 &&
                                board[i + 1][j] == s &&
                                board[i + 2][j] == s &&
                                board[i + 3][j] == s)
                            {
                                   return true;
                            }

                            if (i <= ROWS - 4 && j <= COLS - 4 &&
                                board[i + 1][j + 1] == s &&
                                board[i + 2][j + 2] == s &&
                                board[i + 3][j + 3] == s)
                            {
                                   return true;
                            }

                            if (i >= 3 && j <= COLS - 4 &&
                                board[i - 1][j + 1] == s &&
                                board[i - 2][j + 2] == s &&
                                board[i - 3][j + 3] == s)
                            {
                                   return true;
                            }
                     }
              }
       }

       return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char> &player) const
{
       return n_moves == ROWS * COLS && !is_win(player);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const
{
       std::vector<bgf::Move<char>> valid_moves;
       for (int col = 0; col < COLS; col++)
       {
              if (board[0][col] == BLANK)
              {
                     valid_moves.push_back(bgf::Move<char>(0, col, symbol));
              }
       }
       return valid_moves;
}

FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players()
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

       cout << "Player 1 = X\nPlayer 2 = O\n"
            << endl;
       return {
           create_player("Player 1", 'X'),
           create_player("Player 2", 'O')};
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char> &player)
{
       int col;
       cout << player.get_name() << " (" << player.get_symbol() << ") - Enter your column (0-6): ";
       cin >> col;
       if (col < 0 || col >= 7)
              return nullopt;

       return bgf::Move<char>(0, col, player.get_symbol());
}