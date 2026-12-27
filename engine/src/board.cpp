#include "./../inc/board.h"
#include <vector>

namespace engine
{
    Board::Board()
    {
        board = new int *[3];
        for (int i = 0; i < 3; i++)
        {
            board[i] = new int[3];
            capacity[i] = 0;
            for (int j = 0; j < 3; j++)
            {
                board[i][j] = 0;
            }
        }
    }

    Board::~Board()
    {
        if (board != nullptr)
        {
            for (int i = 0; i < 3; i++)
            {
                delete[] board[i];
            }
            delete[] board;
            board = nullptr;
        }
    }

    void Board::makeMove(int track, int value)
    {
        if (track >= 0 && track < 3 && capacity[track] < 3)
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
        if (track < 0 || track >= 3)
        {
            return;
        }

        std::vector<int> temp;
        for (int i = 0; i < capacity[track]; i++)
        {
            if (board[track][i] != value)
            {
                temp.push_back(board[track][i]);
            }
        }

        for (int i = 0; i < 3; i++)
        {
            if (i < temp.size())
            {
                board[track][i] = temp[i];
            }
            else
            {
                board[track][i] = 0;
            }
        }

        capacity[track] = temp.size();
    }

    int **Board::getBoard()
    {
        return board;
    }
}