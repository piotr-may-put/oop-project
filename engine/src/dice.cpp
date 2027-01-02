#include "./../inc/dice.h"
#include <cstdlib>
#include <random>

namespace engine
{
    namespace
    {
        std::mt19937 &rng()
        {
            static std::random_device rd;
            static std::mt19937 gen(rd());
            return gen;
        }
    }

    Dice::Dice(int maxValue)
    {
        value = -1;
        this->maxValue = maxValue;
    }

    int Dice::roll()
    {
        std::uniform_int_distribution<int> dist(1, maxValue);
        value = dist(rng());
        return value;
    }

    int Dice::getValue()
    {
        return value;
    }
}