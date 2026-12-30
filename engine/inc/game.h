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
        Game(PlayerType player2Type, AIType aiType = AIType::MEDIUM);
        std::vector<int> setMove();
        std::vector<int> setMove(int position);
        int roll();

    private:
        int turn;
        Player player1;
        Player player2;
        Dice dice;
        void initialize(PlayerType player2Type, AIType aiType = AIType::MEDIUM);
        void finishTurn();
        std::vector<int> endGame();
        std::vector<int> getStatus();
    };
}