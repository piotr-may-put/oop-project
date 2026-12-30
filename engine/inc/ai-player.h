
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
        explicit AIPlayer(AIType aiType);
        int getMove(int value) override;

    private:
        AIType aiType;
    };
}