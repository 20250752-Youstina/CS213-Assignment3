#pragma once

#include "BoardGame_Framework.h"

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <array>
#include <optional>
#include <limits>

using namespace std;

class NumericalUI : public bgf::ConsoleUI<int> {

public:

    NumericalUI();

    array<shared_ptr<bgf::Player<int>>, 2>
    setup_players() override;

    optional<bgf::Move<int>>
    get_human_move(const bgf::Player<int>& player) override;

private:

    bgf::PlayerType choose_player_type(const string& label);

    void clear_input();
};

