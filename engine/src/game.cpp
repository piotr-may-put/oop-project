#include "./../inc/game.h"

using namespace std;

namespace engine
{
    Game::Game(PlayerType player2Type, AIType aiType = AIType::MEDIUM)
    {
        initialize(player2Type, aiType);
    }

    void Game::initialize(PlayerType player2Type, AIType aiType = AIType::MEDIUM)
    {
        player1 = LocalPlayer();
        if (player2Type == PlayerType::HUMAN)
        {
            player2 = LocalPlayer();
        }
        else
        {
            player2 = AIPlayer(aiType);
        }
        dice = Dice(6);
        turn = 1;
    }

    int Game::roll()
    {
        return dice.roll();
    }

    int *Game::setMove(int position)
    {
        if (turn = 1)
        {
            player1.board.makeMove(position, dice.getValue());
        }
        else
        {
            player2.board.makeMove(position, dice.getValue());
        }
        int scores[2];
        scores[0] = player1.getScore();
        scores[1] = player2.getScore();
        return scores;
    }
}
