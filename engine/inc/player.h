#pragma once

#include <board.h>

namespace engine
{
    enum class PlayerType
    {
        HUMAN = 0,
        AI = 1
    };

    class Player
    {
    public:
        explicit Player();
        virtual ~Player() = default;
        Board board;
        int getScore();
        PlayerType getType();
        void makeMove(int track, int value);
        virtual int getMove(int value);
        virtual int getMove(int value, const Board *opponentBoard)
        {
            (void)opponentBoard;
            return getMove(value);
        }

    private:
        PlayerType type;
    };
}