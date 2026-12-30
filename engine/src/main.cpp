#include "./../inc/project_Bridge.h"
#include "./../inc/game.h"
#include <memory>
#include <sstream>
#include <string>

namespace
{
    std::unique_ptr<engine::Game> g_game;
}

JNIEXPORT jstring JNICALL Java_project_Bridge_sendCommand(
    JNIEnv *env,
    jobject /* this */,
    jstring command)
{
    const char *rawCmd = env->GetStringUTFChars(command, nullptr);
    std::string input(rawCmd ? rawCmd : "");
    if (rawCmd)
    {
        env->ReleaseStringUTFChars(command, rawCmd);
    }

    std::istringstream iss(input);
    std::string op;

    std::string output;
    iss >> op;

    if (op == "START")
    {
        int playerTypeInput, aiLevelInput;
        iss >> playerTypeInput;
        auto player2Type = static_cast<engine::PlayerType>(playerTypeInput);
        if (playerTypeInput == 1)
        {
            iss >> aiLevelInput;
            auto aiType = static_cast<engine::AIType>(aiLevelInput);
            g_game = std::make_unique<engine::Game>(player2Type, aiType);
        }
        else
        {
            g_game = std::make_unique<engine::Game>(player2Type);
        }
        output = "SUCCESS";
    }
    else if (op == "ROLL")
    {
        if (!g_game)
        {
            output = "ERROR GAME_NOT_STARTED";
        }
        else
        {
            output = "RESULT " + std::to_string(g_game->roll());
        }
    }
    else if (op == "PLACE")
    {
        if (!g_game)
        {
            output = "ERROR GAME_NOT_STARTED";
        }
        int position;
        iss >> position;
        if (position >= 0 && position <= 2)
        {
            std::vector<int> result = g_game->setMove(position);
            std::string status = "";
            for (int i = 0; i < result.size(); i++)
            {
                status += " " + std::to_string(result[i]);
            }

            output = "STATE" + status;
        }
        else
        {
            output = "ERROR WRONG_VALUE";
        }
    }
    else if (op == "PLACE_AI")
    {
        if (!g_game)
        {
            output = "ERROR GAME_NOT_STARTED";
        }
        std::vector<int> result = g_game->setMove();
        std::string status = "";
        for (int i = 0; i < result.size(); i++)
        {
            status += " " + std::to_string(result[i]);
        }

        output = "STATE" + status;
    }
    else
    {
        output = "ERROR INVALID_COMMAND";
    }

    return env->NewStringUTF(output.c_str());
}