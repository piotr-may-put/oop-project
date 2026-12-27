#include "./../inc/board.h"
#include <vector>

namespace engine
{
    Board::Board()
    {
        for (int i = 0; i < 3; i++)
        {
            capacity[i] = 0;
            for (int j = 0; j < 3; j++)
            {
                board[i][j] = 0;
            }
        }
    }

    void Board::makeMove(int track, int value)
    {
        if (capacity[track] < 3)
        {
            board[track][capacity[track]] = value;
            capacity[track]++;
        }
    }

    int Board::getScore()
    {
        int score = 0;
        // TODO: add real scoring logic
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < capacity[i]; j++)
            {
                score += board[i][j];
            }
        }
        return score;
    }

    bool Board::isFull()
    {
        for (int i = 0; i < 3; i++)
        {
            if (capacity[i] < 3)
            {
                return false;
            }
        }
        return true;
    }

    void Board::update(int track, int value)
    {
        std::vector<int> temp;
        for (int i = 0; i < capacity[track]; i++)
        {
            if (board[track][i] != value)
            {
                temp.push_back(board[track][i]);
            }
        }
        for (int i = 0; i < capacity[track]; i++)
        {
            if (i < temp.size())
            {
                board[track][i] = temp[i];
            }
            else
            {
                board[track][i] = 0;
            }
            board[track][i] = temp[i];
        }
        capacity[track] = temp.size();
    }
}