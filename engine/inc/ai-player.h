
#pragma once

#include "player.h"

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
        AIPlayer(AIType aiType);
        int getMove(int value);

    private:
        AIType aiType;
    };
}