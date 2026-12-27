#pragma once

#include <board.h>

namespace engine
{
    enum class PlayerType
    {
        HUMAN,
        AI
    };

    class Player
    {
    public:
        Board board;
        virtual int getScore();
        PlayerType getType();

    private:
        PlayerType type;
    };
}