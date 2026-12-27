/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ps2inline.h"

/* is the screen position in front of the camera and within the square of half-width `half`? */
extern "C" int FInScreenBox(QW position, float half)
{
    int fInside = 0;
    if (LaneZInGeneralRegister(position) > 0.0001f)
    {
        float x = LaneX(position);
        if (-half < x && x < half)
        {
            float y = LaneYInGeneralRegister(position);
            if (-half < y && y < half)
                fInside = 1;
        }
    }
    return fInside;
}
