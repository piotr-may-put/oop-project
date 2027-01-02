#pragma once

#include <player.h>
#include <ai-player.h>
#include <dice.h>
#include <vector>

namespace engine
{
    class Game
    {
    public:
        Game(PlayerType player1Type, AIType ai1Type, PlayerType player2Type, AIType ai2Type);
        std::vector<int> setMove();
        std::vector<int> setMove(int position);
        int roll();

    private:
        int turn;
        Player player1;
        Player player2;
        Dice dice;
        void initialize(AIType ai1Type, AIType ai2Type);
        void initialize(AIType ai2Type);
        void initialize();
        void finishTurn();
        std::vector<int> getStatus();
    };
}