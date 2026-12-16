
#pragma once

#include "FourByFourAI.h"

using namespace std;

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourByFourConsoleUI() : bgf::ConsoleUI<char>(4) {}

    array<shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;
};
