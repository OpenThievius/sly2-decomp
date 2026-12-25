/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rhythm.h"

extern "C" float GLimitLm__FP2LMf(LM *range, float value);

static inline int NMax(int first, int second) { return first >= second ? first : second; }

/* The mean of the last scores (fewer when there are not that many yet, but still over the full count). */
extern "C" float GMeanRhythmScore(RHYTHM *rhythm)
{
    if (rhythm->cscoreMean <= 0)
        return 0.0f;

    float sum = 0.0f;
    int firstIndex = NMax(rhythm->cscore - rhythm->cscoreMean, 0);
    for (int index = rhythm->cscore - 1; index >= firstIndex; index--)
        sum += rhythm->ascore[index];
    return GLimitLm__FP2LMf(&rhythm->lmScore, sum / rhythm->cscoreMean);
}
