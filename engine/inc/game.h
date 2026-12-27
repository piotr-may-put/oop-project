#pragma once

#include <player.h>
#include <ai-player.h>
#include <local-player.h>
#include <dice.h>

namespace engine
{
    class Game
    {
    public:
        Game(PlayerType player2Type, AIType aiType = AIType::MEDIUM);

    private:
        int turn;
        Player player1;
        Player player2;
        Dice dice;
        void initialize(PlayerType player2Type, AIType aiType = AIType::MEDIUM);
        int roll();
        int *setMove(int position);
    };
}