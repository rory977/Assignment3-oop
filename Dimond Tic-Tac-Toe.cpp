#include "Dimond Tic-Tac-Toe.h"

bool DimondBoard::is_cell(int x, int y) const {
    return std::abs(x-3) + std::abs(y-3) <= 3;
}

DimondBoard::DimondBoard() : bgf::Board<char>(7, 7, BLANK) {
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (!is_cell(i, j)) {
                board[i][j] = OUTSIDE;
            }
        }
    }
}


bool DimondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = move.get_symbol();
    return true;
}

std::vector<bgf::Move<char>> DimondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            if ( board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

bool DimondBoard::is_win(const bgf::Player<char>& player) const{
    char s = player.get_symbol();

    int dirx[4] = {0, 1, 1, 1};
    int diry[4] = {1, 0, 1, -1};

    bool has3[4]= {false, false, false, false};
    bool has4[4]= {false, false, false, false};

    for (int x = 0; x < 7; ++x) {
        for (int y = 0; y < 7; ++y) {
            if (board[x][y] != s) {
                continue;
                
            }
            
            for (int d = 0; d < 4; ++d) {


                int count = 0;
            int nx = x, ny = y;
                while (in_bounds(nx, ny) && board[nx][ny] == s) {
                    count++;
                    nx += dirx[d];
                    ny += diry[d];
                }
                if (count>=3) {
                    has3[d] = true;
                }
                if (count>=4) {
                    has4[d] = true;
                }

            }

       
       }
    }
    for (int a=0; a<4; ++a){
        for (int b=0; b<4; ++b){
            if (a!=b && has4[a] && has3[b]){
                return true;
            }
        }
    }


    return false;
}

bool DimondBoard::is_draw(const bgf::Player<char>& player) const {
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (board[i][j] == BLANK) {
                return false;
            }
        }
    }
    return true;
}

DimondConsoleUI::DimondConsoleUI() : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2>
DimondConsoleUI::setup_players()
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
    

std::optional<bgf::Move<char>> DimondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    std::cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0-6) inside the diamond: ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 || std::abs(x - 3) + std::abs(y - 3) > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter (x, y) inside the diamond:";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
