#include "./../inc/game.h"
#include <vector>

using namespace std;

namespace engine
{
    Game::Game(PlayerType player1Type, AIType ai1Type, PlayerType player2Type, AIType ai2Type) : dice(6)
    {
        dice = Dice(6);
        turn = 1;
        if (player1Type == PlayerType::AI)
        {
            initialize(ai1Type, ai2Type);
        }
        else
        {
            if (player2Type == PlayerType::AI)
            {
                initialize(ai2Type);
            }
            else
            {
                initialize();
            }
        }
    }

    void Game::initialize(AIType ai1Type, AIType ai2Type)
    {
        player1 = AIPlayer(ai1Type);
        player2 = AIPlayer(ai2Type);
    }

    void Game::initialize(AIType ai2Type)
    {
        player1 = Player();
        player2 = AIPlayer(ai2Type);
    }

    void Game::initialize()
    {
        player1 = Player();
        player2 = Player();
    }

    int Game::roll()
    {
        return dice.roll();
    }

    std::vector<int> Game::setMove(int position)
    {
        if (player1.board.isFull() || player2.board.isFull())
        {
            return getStatus();
        }
        int diceValue = dice.getValue();
        if (turn == 1)
        {
            player1.makeMove(position, diceValue);
            player2.board.update(position, diceValue);
        }
        else
        {
            player2.makeMove(position, diceValue);
            player1.board.update(position, diceValue);
        }
        finishTurn();
        return getStatus();
    }

    std::vector<int> Game::setMove()
    {
        if (player1.board.isFull() || player2.board.isFull())
        {
            return getStatus();
        }
        int diceValue = dice.getValue();
        if (turn == 1)
        {
            int move = player1.getMove(diceValue, &player1.board);
            if (move < 0)
            {
                finishTurn();
                return getStatus();
            }
            player1.makeMove(move, diceValue);
            player2.board.update(move, diceValue);
        }
        else
        {
            int move = player2.getMove(diceValue, &player1.board);
            if (move < 0)
            {
                finishTurn();
                return getStatus();
            }
            player2.makeMove(move, diceValue);
            player1.board.update(move, diceValue);
        }

        finishTurn();
        return getStatus();
    }

    std::vector<int> Game::getStatus()
    {
        std::vector<int> result;
        bool finihed = false;
        if (player1.board.isFull() || player2.board.isFull())
        {
            result.push_back(-1);
            finihed = true;
        }
        else
        {
            result.push_back(1);
        }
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
        if (finihed)
        {
            if (result[1] > result[2])
            {
                result.push_back(1);
            }
            else if (result[1] < result[2])
            {
                result.push_back(2);
            }
            else
            {
                result.push_back(0);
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
