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

    int Board::getScore() const
    {
        int score = 0;

        for (int i = 0; i < 3; i++)
        {
            int counts[7] = {0};

            for (int j = 0; j < capacity[i]; j++)
            {
                int val = board[i][j];
                if (val >= 1 && val <= 6)
                {
                    counts[val]++;
                }
            }

            for (int val = 1; val <= 6; val++)
            {
                if (counts[val] > 0)
                {
                    score += val * counts[val] * counts[val];
                }
            }
        }

        return score;
    }

    bool Board::isFull() const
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
            if (i < (int)temp.size())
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

    int **Board::getBoard() const
    {
        return board;
    }

    const int *Board::getCapacities() const
    {
        return capacity;
    }

    Board::Board(const Board &other)
    {
        board = new int *[3];
        for (int i = 0; i < 3; i++)
        {
            board[i] = new int[3];
            capacity[i] = other.capacity[i];
            for (int j = 0; j < 3; j++)
            {
                board[i][j] = (other.board != nullptr && other.board[i] != nullptr)
                                  ? other.board[i][j]
                                  : 0;
            }
        }
    }

    Board &Board::operator=(const Board &other)
    {
        if (this == &other)
        {
            return *this;
        }

        int **newBoard = new int *[3];
        for (int i = 0; i < 3; i++)
        {
            newBoard[i] = new int[3];
            for (int j = 0; j < 3; j++)
            {
                newBoard[i][j] = (other.board != nullptr && other.board[i] != nullptr)
                                     ? other.board[i][j]
                                     : 0;
            }
        }

        if (board != nullptr)
        {
            for (int i = 0; i < 3; i++)
            {
                delete[] board[i];
            }
            delete[] board;
        }

        board = newBoard;
        for (int i = 0; i < 3; i++)
        {
            capacity[i] = other.capacity[i];
        }

        return *this;
    }

}