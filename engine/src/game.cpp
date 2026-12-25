#include "./../inc/game.h"

using namespace std;

namespace engine {
    Game::Game(PlayerType player2Type, AIType aiType = AIType::MEDIUM)  {
        player1 = LocalPlayer();
        if (player2Type == PlayerType::HUMAN) {
            player2 = LocalPlayer();
        } else {
            player2 = AIPlayer(aiType);
        }
    }
}
