#include "./../inc/ai-strategy.h"
#include <limits>

namespace engine
{
    int MediumAIStrategy::getBestMove(const Board &ownBoard, const Board *opponentBoard, int rollValue)
    {
        const int *ownCaps = ownBoard.getCapacities();
        int **ownGrid = ownBoard.getBoard();
        const int *oppCaps = (opponentBoard != nullptr) ? opponentBoard->getCapacities() : nullptr;
        int **oppGrid = (opponentBoard != nullptr) ? opponentBoard->getBoard() : nullptr;

        if (ownCaps == nullptr || ownGrid == nullptr)
        {
            return -1;
        }

        int bestCol = -1;
        int bestScore = std::numeric_limits<int>::min();

        for (int col = 0; col < 3; ++col)
        {
            if (ownCaps[col] < 0 || ownCaps[col] >= 3 || ownGrid[col] == nullptr)
            {
                continue;
            }

            int ownMatches = 0;
            for (int row = 0; row < ownCaps[col]; ++row)
            {
                if (ownGrid[col][row] == rollValue)
                {
                    ++ownMatches;
                }
            }
            const int ownDelta = rollValue * (2 * ownMatches + 1);

            int oppDelta = 0;
            if (oppGrid != nullptr && oppCaps != nullptr && oppCaps[col] > 0 && oppGrid[col] != nullptr)
            {
                int oppMatches = 0;
                for (int row = 0; row < oppCaps[col]; ++row)
                {
                    if (oppGrid[col][row] == rollValue)
                    {
                        ++oppMatches;
                    }
                }
                oppDelta = rollValue * oppMatches * oppMatches;
            }

            const int score = ownDelta * 10 + oppDelta * 12 + (3 - ownCaps[col]) * 2;
            if (score > bestScore)
            {
                bestScore = score;
                bestCol = col;
            }
        }

        return bestCol;
    }
}
