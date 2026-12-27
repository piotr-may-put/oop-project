#include "./../inc/game.h"
#include <vector>

using namespace std;

namespace engine
{
    Game::Game(PlayerType player2Type, AIType aiType) : dice(6)
    {
        initialize(player2Type, aiType);
    }

    void Game::initialize(PlayerType player2Type, AIType aiType)
    {
        player1 = Player();
        if (player2Type == PlayerType::HUMAN)
        {
            player2 = Player();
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

    std::vector<int> Game::setMove(int position)
    {
        int diceValue = dice.getValue();
        if (turn = 1)
        {
            player1.makeMove(position, diceValue);
            player2.board.update(position, diceValue);
        }
        else
        {
            player2.makeMove(position, diceValue);
            player1.board.update(position, diceValue);
        }
        turn;
        finishTurn();
        return getStatus();
    }

    std::vector<int> Game::setMove()
    {
        int diceValue = dice.getValue();
        int move = player2.getMove(diceValue);
        player2.makeMove(move, diceValue);
        player1.board.update(move, diceValue);
        finishTurn();
        return getStatus();
    }

    std::vector<int> Game::getStatus()
    {
        std::vector<int> result;
        result.push_back(player1.getScore());
        result.push_back(player2.getScore());
        int **board1 = player1.board.getBoard();
        int **board2 = player2.board.getBoard();
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                result.push_back(board1[i][j]);
            }
        }
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                result.push_back(board2[i][j]);
            }
        }
        return result;
    }

    void Game::finishTurn()
    {
        turn++;
        if (turn > 2)
        {
            turn -= 2;
        }
    }
}
