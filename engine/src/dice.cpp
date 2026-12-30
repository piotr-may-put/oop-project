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
        value = 1 + rand() % (maxValue);
        return value;
    }

    int Dice::getValue()
    {
        return value;
    }
}