#pragma once

#include <board.h>

namespace engine {
    enum class PlayerType {
        HUMAN,
        AI
    };

    class Player {
        public: 
            virtual int getMove(int value);
            Board board;
            virtual int getScore();
            PlayerType getType();
        private:
            PlayerType type;
    };
}