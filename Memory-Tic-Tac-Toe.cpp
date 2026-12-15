#include "Memory-Tic-Tac-Toe.h"

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, BLANK)
{
}
bool MemoryBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }
    board[x][y] = symbol;
    ++n_moves;
    return true;
}

bool MemoryBoard::three_in_row(char symbol) const
{
    if (symbol == BLANK)
    {
        return false;
    }

    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol))
        {
            return true;
        }
    }

    return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
           (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

bool MemoryBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s))
        {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}
bool MemoryBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves >= 9 && !is_win(player);
}
std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const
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
std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const
{
    auto display = board;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (display[i][j] != BLANK)
            {
                display[i][j] = '?';
            }
        }
    }
    return display;
}

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MemoryConsoleUI::setup_players()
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
        create_player("Player 2", 'O')};
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;

    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter (x, y) between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
