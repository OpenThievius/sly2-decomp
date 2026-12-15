// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
extern "C" float GLimitLm__FP2LMf(LM *, float);
/* The compiler keeps the rhythm pointer in a0 and uses a1 for the window. Retail keeps the pointer in a2,
   the window in a0, and emits two additional moves around the lower-bound clamp. */
extern "C" float GMeanRhythmScore(RHYTHM *rhythm)
{
    if (rhythm->cscoreMean <= 0)
        return 0.0f;
    float sum = 0.0f;
    int first = rhythm->cscore - rhythm->cscoreMean;
    if (first < 0)
        first = 0;
    for (int i = rhythm->cscore - 1; i >= first; i--)
        sum += rhythm->ascore[i];
    return GLimitLm__FP2LMf(&rhythm->lmScore, sum / (float)rhythm->cscoreMean);
}
