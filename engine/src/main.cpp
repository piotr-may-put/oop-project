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
        int playerType, aiLevel;
        iss >> playerType;
        if (playerType == 1)
        {
            iss >> aiLevel;
        }
        g_game = std::make_unique<engine::Game>(playerType, aiLevel);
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
            int scores = g_game->setMove(position);
            output = "SUCCESS " + std::to_string(scores[0]) + " " + std::to_string(scores[1]);
        }
        else
        {
            output = "ERROR WRONG_VALUE";
        }
    }
    else
    {
        output = "ERROR INVALID_COMMAND";
    }

    return env->NewStringUTF(output.c_str());
}