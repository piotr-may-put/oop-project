#pragma once

namespace engine
{
    class Dice
    {
    public:
        Dice(int maxValue);
        int roll();
        int getValue();

    private:
        int value;
        int maxValue;
    };
}