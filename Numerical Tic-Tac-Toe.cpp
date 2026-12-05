#include "Numerical Tic-Tac-Toe.h"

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


bool NumericalBoard::is_draw(const bgf::Player<int> &player) const {
       if(n_moves == 9 && !is_win(player)) {
              return true;
       }
       return false;
}