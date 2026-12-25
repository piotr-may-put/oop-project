
#pragma once

#include "player.h"

namespace engine {
    enum class AIType {
        EASY,
        MEDIUM,
        HARD
    };

    class AIPlayer : public Player {
        public:
            AIPlayer(AIType aiType);
            int getMove(int value) override;
            int getScore() override;
        private:
            AIType aiType;
    };
}