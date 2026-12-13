#include "Pyramid-Tic-Tac-Toe.h"

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK) {
        board[0][0] = 'P';
        board[0][1] = 'P';
        board[0][3] = 'P';
        board[0][4] = 'P';
        board[1][0] = 'P';
        board[1][4] = 'P';

}

bool PyramidBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || (x == 0 && y == 0) || (x == 0 && y == 1) || (x == 0 && y == 3) || (x == 0 && y == 4) || (x == 1 && y == 0) || (x == 1 && y == 4))
    {
        return false;
    }
    board[x][y] = sym;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const
{
    char s = player.get_symbol();
    if (board[0][2] == s && board[1][2] == s && board[2][2] == s ||
        board[1][1] == s && board[1][2] == s && board[1][3] == s ||
        board[2][0] == s && board[2][1] == s && board[2][2] == s || 
        board[2][2] == s && board[2][3] == s && board[2][4] == s ||
        board[2][1] == s && board[2][2] == s && board[2][3] == s ) {
        return true;
    }

    return (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
       (board[0][2] == s && board[1][3] == s && board[2][4] == s);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const
{
    std::vector <bgf::Move<char>> valid_moves;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == BLANK)
            {
                valid_moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return valid_moves;    
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    if (!is_win(player) && get_valid_moves(player.get_symbol()).empty())
    {
        return true;
    }
    return false;
}


PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players()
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
    
       return {
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    std::cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row (0-2) and column (0-4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter (x, y) between 0 and 2 rows and 0 and 4 columns: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

