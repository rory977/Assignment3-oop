#include "4x4-Tic-Tac-Toe.h"

fxfBoard::fxfBoard()
    : bgf::Board<char>(4, 4, BLANK) 
{
    for(int i = 0; i < 4; i++)
    {
        board[0][i] = 'X';
        board[3][i] = 'O';
    }
}

bool fxfBoard::update_board(const bgf::Move<char>& move) 
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    auto ori = move.get_origin();
    int h = ori->first;
    int g = ori->second;

    if (!in_bounds(x, y) || !in_bounds(h, g) || board[h][g] != sym || board[x][y] != BLANK)
    {
        return false;
    }

    if (board[h][g] == BLANK)
    {
        return false;
    }
    if (abs(x - h) + abs(y - g) != 1)
    {
        return false;
    }
    board[h][g] = BLANK;
    board[x][y] = sym;
    return true;
}

bool fxfBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int i = 0; i < 4; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s ) ||
            (board[i][1] == s && board[i][2] == s && board[i][3] == s ) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s ) ||
            (board[1][i] == s && board[2][i] == s && board[3][i] == s )) {
            return true;
        }
    }
        return  (board[1][0] == s && board[2][1] == s && board[2][2] == s ) ||
                (board[0][0] == s && board[1][1] == s && board[2][2] == s ) ||
                (board[0][1] == s && board[1][2] == s && board[2][3] == s ) ||
                (board[1][1] == s && board[2][2] == s && board[3][3] == s ) ||
                (board[1][3] == s && board[2][2] == s && board[3][1] == s ) ||
                (board[0][3] == s && board[1][2] == s && board[2][1] == s ) ||
                (board[1][2] == s && board[2][1] == s && board[3][0] == s ) ||
                (board[0][2] == s && board[1][1] == s && board[2][0] == s );
        }
    


std::vector<bgf::Move<char>> fxfBoard::get_valid_moves(char symbol) const
{
    std::vector <bgf::Move<char>> valid_moves;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == symbol)
            {
                if (i != 0 && board[i-1][j] == BLANK)
                {
                    valid_moves.push_back(bgf::Move<char>(i-1, j, symbol, i, j));
                }
                if (i != 3 && board[i+1][j] == BLANK)
                {
                    valid_moves.push_back(bgf::Move<char>(i+1, j, symbol, i, j));
                }
                if (j != 0 && board[i][j-1] == BLANK)
                {
                    valid_moves.push_back(bgf::Move<char>(i, j-1, symbol, i, j));
                }
                if (j != 3 && board[i][j+1] == BLANK)
                {
                    valid_moves.push_back(bgf::Move<char>(i, j+1, symbol, i, j));
                }
            }
        }
    }
    return valid_moves;    
}

bool fxfBoard::is_draw(const bgf::Player<char>& player) const 
{
    if (!is_win(player) && get_valid_moves(player.get_symbol()).empty()) 
    {
        return true;
    }
    return false;
}

fxfConsoleUI::fxfConsoleUI() : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
fxfConsoleUI::setup_players()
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

std::optional<bgf::Move<char>> fxfConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int h, g, x, y;

    std::cout << player.get_name() << " (" << player.get_symbol()
         << "), enter origin cell position (0-3): ";

    while (!(std::cin >> h >> g) || h < 0 || h > 3 || g < 0 || g > 3 || player.get_board_ptr()->get_cell(h, g) != player.get_symbol()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter (origin x, origin y) between 0 and 3: ";
    }
    std::cout << "Enter destination cell position (0-3): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 3 || y < 0 || y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter (destination x, destination y) between 0 and 3: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol(), h, g);
}


