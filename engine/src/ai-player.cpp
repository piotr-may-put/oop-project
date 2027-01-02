#include "./../inc/ai-player.h"

namespace engine
{
    AIPlayer::AIPlayer(AIType type) : Player()
    {
        if (type == AIType::EASY)
        {
            strategy = EasyAIStrategy();
        }
        else if (type == AIType::MEDIUM)
        {
            strategy = MediumAIStrategy();
        }
        else
        {
            strategy = HardAIStrategy();
        }
    }

    int AIPlayer::getMove(int value)
    {
        return getMove(value);
    }

    int AIPlayer::getMove(int value, const Board *opponentBoard)
    {
        return strategy.getBestMove(board, opponentBoard, value);
    }
}