
#pragma once

#include "BoardGame_Framework.h"
#include "FiveByFive_Game.h"

#include <array>
#include <memory>
#include <optional>
#include <string>

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
