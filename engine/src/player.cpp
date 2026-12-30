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
        return -1;
    }
}