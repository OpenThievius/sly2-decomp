/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rhythm.h"

extern "C" float GLimitLm__FP2LMf(LM *plm, float g);

static inline int NMax(int a, int b) { return a >= b ? a : b; }

extern "C" float GMeanRhythmScore(RHYTHM *prhythm)
{
    if (prhythm->cscoreMean <= 0)
        return 0.0f;

    float gSum = 0.0f;
    int iscoreFirst = NMax(prhythm->cscore - prhythm->cscoreMean, 0);
    for (int iscore = prhythm->cscore - 1; iscore >= iscoreFirst; iscore--)
        gSum += prhythm->ascore[iscore];
    return GLimitLm__FP2LMf(&prhythm->lmScore, gSum / prhythm->cscoreMean);
}
