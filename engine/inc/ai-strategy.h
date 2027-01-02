
#pragma once
#include "board.h"

namespace engine
{

    class AIStrategy
    {
    public:
        virtual ~AIStrategy();
        virtual int getBestMove(const Board &ownBoard, const Board *opponentBoard, int rollValue);
    };

    class EasyAIStrategy : public AIStrategy
    {
    public:
        int getBestMove(const Board &ownBoard, const Board *opponentBoard, int rollValue) override;
    };

    class MediumAIStrategy : public AIStrategy
    {
    public:
        int getBestMove(const Board &ownBoard, const Board *opponentBoard, int rollValue) override;
    };

    class HardAIStrategy : public AIStrategy
    {
    public:
        HardAIStrategy();
        int getBestMove(const Board &ownBoard, const Board *opponentBoard, int rollValue) override;

    private:
        int maxDepth_;
        static void applyMove(Board &actor, Board &opponent, int col, int diceValue);
        static double evaluate(const Board &own, const Board &opp);
        static int quickMovePriority(const Board &own, const Board &opp, int col, int rollValue);
        double expectOpponentChance(
            const Board &own,
            const Board &opp,
            int depth,
            double alpha,
            double beta) const;
        double minOpponentMove(
            const Board &own,
            const Board &opp,
            int die,
            int depth,
            double alpha,
            double beta) const;
        double expectSelfChance(
            const Board &own,
            const Board &opp,
            int depth,
            double alpha,
            double beta) const;
        double maxOwnMove(
            const Board &own,
            const Board &opp,
            int die,
            int depth,
            double alpha,
            double beta) const;
    };
}