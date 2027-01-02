#include "./../inc/ai-strategy.h"
#include "./../inc/board.h"
#include <algorithm>
#include <limits>

namespace engine
{

    HardAIStrategy::HardAIStrategy()
    {
        maxDepth_ = 2;
    }

    int HardAIStrategy::getBestMove(const Board &ownBoard, const Board *opponentBoard, int rollValue)
    {
        const int *ownCaps = ownBoard.getCapacities();
        if (ownCaps == nullptr)
        {
            return -1;
        }

        Board emptyOpp;
        const Board &oppInit = (opponentBoard != nullptr) ? *opponentBoard : emptyOpp;

        int bestCol = -1;
        double bestValue = -std::numeric_limits<double>::infinity();

        // Order moves: columns that clear opponent dice or build combos first
        int order[3] = {0, 1, 2};
        std::sort(order, order + 3, [&](int a, int b)
                  { return quickMovePriority(ownBoard, oppInit, a, rollValue) >
                           quickMovePriority(ownBoard, oppInit, b, rollValue); });

        for (int idx = 0; idx < 3; ++idx)
        {
            int col = order[idx];
            if (col < 0 || col >= 3 || ownCaps[col] >= 3)
            {
                continue;
            }

            Board nextOwn = ownBoard;
            Board nextOpp = oppInit;
            applyMove(nextOwn, nextOpp, col, rollValue);

            double val = expectOpponentChance(
                nextOwn,
                nextOpp,
                maxDepth_ - 1,
                -std::numeric_limits<double>::infinity(),
                std::numeric_limits<double>::infinity());

            if (val > bestValue)
            {
                bestValue = val;
                bestCol = col;
            }
        }

        return bestCol;
    }

    void HardAIStrategy::applyMove(Board &actor, Board &opponent, int col, int diceValue)
    {
        actor.makeMove(col, diceValue);
        opponent.update(col, diceValue);
    }

    double HardAIStrategy::evaluate(const Board &own, const Board &opp)
    {
        if (own.isFull() || opp.isFull())
        {
            int diff = own.getScore() - opp.getScore();
            if (diff > 0)
                return 100000.0 + diff;
            if (diff < 0)
                return -100000.0 + diff;
            return 0.0;
        }

        const int *ownCaps = own.getCapacities();
        const int *oppCaps = opp.getCapacities();
        int capBias = 0;
        if (ownCaps && oppCaps)
        {
            int ownFree = (3 - ownCaps[0]) + (3 - ownCaps[1]) + (3 - ownCaps[2]);
            int oppFree = (3 - oppCaps[0]) + (3 - oppCaps[1]) + (3 - oppCaps[2]);
            capBias = (ownFree - oppFree) * 2;
        }

        return static_cast<double>(own.getScore() - opp.getScore()) * 10.0 + capBias;
    }

    int HardAIStrategy::quickMovePriority(const Board &own, const Board &opp, int col, int rollValue)
    {
        const int *ownCaps = own.getCapacities();
        const int *oppCaps = opp.getCapacities();
        int **ownGrid = own.getBoard();
        int **oppGrid = opp.getBoard();
        if (!ownCaps || !ownGrid || ownCaps[col] >= 3)
            return -1000000;

        int priority = 0;
        for (int r = 0; r < ownCaps[col]; ++r)
        {
            if (ownGrid[col][r] == rollValue)
                priority += rollValue * 10;
        }
        if (oppCaps && oppGrid)
        {
            for (int r = 0; r < oppCaps[col]; ++r)
            {
                if (oppGrid[col][r] == rollValue)
                    priority += rollValue * 12;
            }
        }
        return priority;
    }

    double HardAIStrategy::expectOpponentChance(
        const Board &own,
        const Board &opp,
        int depth,
        double alpha,
        double beta) const
    {
        if (depth <= 0 || own.isFull() || opp.isFull())
        {
            return evaluate(own, opp);
        }

        constexpr double kMinPossible = -120000.0;
        constexpr double kMaxPossible = 120000.0;

        double sum = 0.0;
        for (int die = 1; die <= 6; ++die)
        {
            // Remaining-dice upper-bound pruning (star/bound style)
            int remainingDice = 6 - die;
            double optimisticMax = (sum + remainingDice * kMaxPossible) / 6.0;
            if (optimisticMax <= alpha)
            {
                return alpha;
            }

            double pessimisticMin = (sum + remainingDice * kMinPossible) / 6.0;
            if (pessimisticMin >= beta)
            {
                return beta;
            }

            sum += minOpponentMove(own, opp, die, depth - 1, alpha, beta);
        }
        return sum / 6.0;
    }

    double HardAIStrategy::minOpponentMove(
        const Board &own,
        const Board &opp,
        int die,
        int depth,
        double alpha,
        double beta) const
    {
        const int *oppCaps = opp.getCapacities();
        if (!oppCaps || own.isFull() || opp.isFull())
        {
            return evaluate(own, opp);
        }

        double best = std::numeric_limits<double>::infinity();
        bool moved = false;

        for (int col = 0; col < 3; ++col)
        {
            if (oppCaps[col] >= 3)
                continue;
            moved = true;

            Board nextOwn = own;
            Board nextOpp = opp;
            applyMove(nextOpp, nextOwn, col, die);

            double val = expectSelfChance(nextOwn, nextOpp, depth - 1, alpha, beta);
            if (val < best)
                best = val;
            if (best < beta)
                beta = best;
            if (beta <= alpha)
                break; // alpha-beta cutoff
        }

        return moved ? best : evaluate(own, opp);
    }

    double HardAIStrategy::expectSelfChance(
        const Board &own,
        const Board &opp,
        int depth,
        double alpha,
        double beta) const
    {
        if (depth <= 0 || own.isFull() || opp.isFull())
        {
            return evaluate(own, opp);
        }

        double sum = 0.0;
        for (int die = 1; die <= 6; ++die)
        {
            sum += maxOwnMove(own, opp, die, depth - 1, alpha, beta);
        }
        return sum / 6.0;
    }

    double HardAIStrategy::maxOwnMove(
        const Board &own,
        const Board &opp,
        int die,
        int depth,
        double alpha,
        double beta) const
    {
        const int *ownCaps = own.getCapacities();
        if (!ownCaps || own.isFull() || opp.isFull())
        {
            return evaluate(own, opp);
        }

        double best = -std::numeric_limits<double>::infinity();
        bool moved = false;

        for (int col = 0; col < 3; ++col)
        {
            if (ownCaps[col] >= 3)
                continue;
            moved = true;

            Board nextOwn = own;
            Board nextOpp = opp;
            applyMove(nextOwn, nextOpp, col, die);

            double val = expectOpponentChance(nextOwn, nextOpp, depth - 1, alpha, beta);
            if (val > best)
                best = val;
            if (best > alpha)
                alpha = best;
            if (beta <= alpha)
                break; // alpha-beta cutoff
        }

        return moved ? best : evaluate(own, opp);
    }
}