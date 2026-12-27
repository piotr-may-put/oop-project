#include "./../inc/ai-player.h"

namespace engine
{
    AIPlayer::AIPlayer(AIType type) : Player()
    {
        if (type == AIType::HARD)
        {
            // set strategy
        }
    }

    int AIPlayer::getMove(int value)
    {
        // use strategy
        int **boardStatus = board.getBoard();
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (boardStatus[i][j] == 0)
                {
                    return i;
                }
            }
        }
        return -1;
    }
}