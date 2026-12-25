#include "sly2.h"
extern "C" double logf(double);
// The exponent of the first decimal digit of a positive value (the floor of its logarithm), 0 for the others.
extern "C" int GetDecimalExponent(double value)
{
    int exponent;
    if (value > 0.0) {
        double logarithm = logf(value);
        exponent = (int)logarithm;
        if (logarithm < 0.0) {
            if (logarithm != (double)exponent)
                exponent = exponent - 1;
        }
    } else
        exponent = 0;
    return exponent;
}
