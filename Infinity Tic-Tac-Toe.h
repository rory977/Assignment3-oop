#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    InfinityBoard();

public:

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;


};


class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
