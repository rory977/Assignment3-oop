#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <queue>
#include <optional>
#include <memory>

class MemoryBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool three_in_row(char symbol) const;
    struct CellPos {
        int x;
        int y;   
    };
    std::queue<CellPos> move_history;    

public:
    MemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    
    std::vector<std::vector<char>> get_display_matrix() const override;

};


class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
