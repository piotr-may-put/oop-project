#pragma once

#include <vector>

namespace engine
{
    class Board
    {
    private:
        int **board;
        int capacity[3];

    public:
        Board();
        ~Board();
        void makeMove(int track, int value);
        int getScore();
        bool isFull();
        void update(int track, int value);
        int **getBoard();
        Board(const Board &other);
        Board &operator=(const Board &other);
    };
}
