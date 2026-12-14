#pragma once

#include "BoardGame_Framework.h"
#include "FiveByFive_Game.h"

class FiveByFiveAI : public bgf::Player<char> {
public:
    FiveByFiveAI(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};