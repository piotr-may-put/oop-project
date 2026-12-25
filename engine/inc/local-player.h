
#pragma once

#include "player.h"

namespace engine {
    enum class AIType {
        EASY,
        MEDIUM,
        HARD
    };

    class LocalPlayer : public Player {
        public:
            LocalPlayer();
            int getMove(int value) override;
            int getScore() override;
        private:
            AIType aiType;
    };
}