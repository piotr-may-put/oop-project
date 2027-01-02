#include "./../inc/project_Bridge.h"
#include "./../inc/game.h"
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    std::unique_ptr<engine::Game> g_game;

    std::string formatStateResponse(const std::vector<int> &result)
    {
        std::string status;
        for (int value : result)
        {
            status += " " + std::to_string(value);
        }
        return "STATE" + status;
    }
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
        int p1TypeInput = 0;
        int p2TypeInput = 0;
        int ai1LevelInput = 0;
        int ai2LevelInput = 0;

        if (!(iss >> p1TypeInput >> p2TypeInput))
        {
            output = "ERROR INVALID_ARGS";
        }
        else
        {
            auto p1Type = static_cast<engine::PlayerType>(p1TypeInput);
            auto p2Type = static_cast<engine::PlayerType>(p2TypeInput);

            if (p1Type == engine::PlayerType::AI && !(iss >> ai1LevelInput))
            {
                ai1LevelInput = 0;
            }
            if (p2Type == engine::PlayerType::AI && !(iss >> ai2LevelInput))
            {
                ai2LevelInput = ai1LevelInput;
            }

            auto ai1Type = static_cast<engine::AIType>(ai1LevelInput);
            auto ai2Type = static_cast<engine::AIType>(ai2LevelInput);

            g_game = std::make_unique<engine::Game>(p1Type, ai1Type, p2Type, ai2Type);
            output = "SUCCESS";
        }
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
        else
        {
            int position = -1;
            if (!(iss >> position) || position < 0 || position > 2)
            {
                output = "ERROR WRONG_VALUE";
            }
            else
            {
                output = formatStateResponse(g_game->setMove(position));
            }
        }
    }
    else if (op == "PLACE_AI")
    {
        if (!g_game)
        {
            output = "ERROR GAME_NOT_STARTED";
        }
        else
        {
            output = formatStateResponse(g_game->setMove());
        }
    }
    else
    {
        output = "ERROR INVALID_COMMAND";
    }

    return env->NewStringUTF(output.c_str());
}
