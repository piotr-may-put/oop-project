#include "./../inc/dice.h"
#include <cstdlib>

namespace engine
{
    Dice::Dice(int maxValue)
    {
        value = -1;
        this->maxValue = maxValue;
    }

    int Dice::roll()
    {
        value = rand() % (maxValue + 1);
        return value;
    }

    int Dice::getValue()
    {
        return value;
    }
}