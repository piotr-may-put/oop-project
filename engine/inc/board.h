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
        int getScore() const;
        bool isFull() const;
        void update(int track, int value);
        int **getBoard() const;
        const int *getCapacities() const;
        Board(const Board &other);
        Board &operator=(const Board &other);
    };
}
