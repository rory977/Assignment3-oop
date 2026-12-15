#include "Word-Tic-Tac-Toe.h"
#include <cctype>
#include <fstream>


WordBoard::WordBoard() : bgf::Board<char>(3, 3, BLANK) {
    std::ifstream file("dic.txt");
    std::string word;

    while (file >> word) {
        for (char& c : word) {
            c = std::toupper(c);
        }
        words.push_back(word);
    }
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = std::toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    
    if (letter < 'A' || letter > 'Z') {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool WordBoard::is_word(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) {
        return false;
    }

    std::string forward = {a, b, c};
    std::string backward = {c, b, a};

    for (const std::string& w : words) {
        if (w == forward || w == backward) {
            return true;
        }
    }
    return false;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    for (int i = 0; i < 3; i++) {
        if (is_word(board[i][0], board[i][1], board[i][2])) return true;   
        if (is_word(board[0][i], board[1][i], board[2][i])) return true;   
    }
    if (is_word(board[0][0], board[1][1], board[2][2])) return true;       
    if (is_word(board[0][2], board[1][1], board[2][0])) return true;      
    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}


std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; letter++) {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }
    return moves;
}



WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
 WordConsoleUI::setup_players()
 { 
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {

            display_message("Smart AI is not supported. Please choose Human or Random Computer.");
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    std::cout << "\n" << player.get_name() << ", enter x, y (0 to 2) and a letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha(letter)) {
        if (std::cin.eof()) return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter x (0-2), y (0-2) and a letter: ";
    }

    return bgf::Move<char>(x, y, letter);
}
