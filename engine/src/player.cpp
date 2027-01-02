#include "./../inc/player.h"

namespace engine
{
    Player::Player() : board(), type(PlayerType::HUMAN)
    {
    }

    int Player::getScore()
    {
        return board.getScore();
    }

    void Player::makeMove(int pos, int val)
    {
        board.makeMove(pos, val);
    }

    int Player::getMove(int value)
    {
        if (value < 0 || value > 6)
            return -1;
        for (int i = 0; i < 3; i++)
        {
            if (board.getCapacities()[i] < 3)
            {
                return i;
            }
        }
        return -1;
    }
}