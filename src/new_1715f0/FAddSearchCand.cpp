// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "vu0inline.h"
#include "lm.h"
#include "goalsearch.h"

int FCheckLm(LM *, float);
float RadNormalize(float);

extern "C" {
void ConvertOffsetToSpherical(QW, float *, float *, float *);
extern LM RO_002A53C0;
extern LM RO_002A53C8;

int FAddSearchCand(SEARCH *search)
{
    float pan, tilt, length;
    QW posCand = search->posCand;
    QW posOrigin = search->posOrigin;
    QW offset = VectorSub(posCand, posOrigin);
    ConvertOffsetToSpherical(offset, &pan, &tilt, &length);
    if (!FCheckLm(&RO_002A53C0, length))
        return 0;
    if (!FCheckLm(&RO_002A53C8, tilt))
        return 0;
    u32 icand = search->ccand;
    if (icand >= 64)
        return 0;
    SEARCHCAND *pcand = &search->acand[icand];
    search->ccand = icand + 1;
    pcand->pos = search->posCand;
    float rad = RadNormalize(pan - search->radOrigin);
    pcand->rad = rad;
    if (rad < 0.0f)
        pcand->rad = 6.2831855f - rad;
    return 1;
}
}
