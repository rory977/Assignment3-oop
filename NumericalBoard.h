#pragma once

#include "BoardGame_Framework.h"

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;

    bool is_used(int number) const;

public:
    NumericalBoard();


    bool update_board(const bgf::Move<int>& move) override;

    
};
 