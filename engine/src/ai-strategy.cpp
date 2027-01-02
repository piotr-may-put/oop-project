#include "./../inc/ai-strategy.h"
#include "./../inc/board.h"
#include <limits>
namespace engine
{
    AIStrategy::~AIStrategy() = default;

    int AIStrategy::getBestMove(const Board &ownBoard, const Board *opponentBoard, int rollValue)
    {
        (void)ownBoard;
        (void)opponentBoard;
        (void)rollValue;
        return -1;
    }

    int EasyAIStrategy::getBestMove(const Board &ownBoard, const Board *opponentBoard, int rollValue)
    {
        const int *campacity = ownBoard.getCapacities();
        const int *oppententCampacity = opponentBoard->getCapacities();
        for (int i = 0; i < 3; i++)
        {
            if (campacity[i] < 3 && (oppententCampacity[i] == 0 || rollValue % 2))
            {
                return i;
            }
        }
        for (int i = 0; i < 3; i++)
        {
            if (campacity[i] < 3)
            {
                return i;
            }
        }
        return -1;
    }
}
