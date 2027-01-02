
#pragma once

#include "player.h"
#include "ai-strategy.h"

namespace engine
{
    enum class AIType
    {
        EASY = 0,
        MEDIUM = 1,
        HARD = 2
    };

    class AIPlayer : public Player
    {
    public:
        explicit AIPlayer(AIType aiType);
        int getMove(int value) override;
        int getMove(int value, const Board *opponentBoard) override;

    private:
        AIType aiType;
        AIStrategy strategy;
    };
}