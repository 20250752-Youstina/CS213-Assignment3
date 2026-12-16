
#pragma once

#include "BoardGame_Framework.h"

using namespace std;

class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
    PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

    array<shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;
};
