// SPDX-License-Identifier: GPL-3.0-or-later
#include "bomb.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" float g_2dded0;

extern "C" void UpdateSo(BOMB *);
extern "C" void DetonateBomb(BOMB *);
extern "C" void UpdateBombCustomXps(BOMB *);

extern "C" void UpdateBomb__FP4BOMBf(BOMB *pbomb)
{
    UpdateSo(pbomb);
    if (pbomb->tDetonate <= g_2dded0) {
        DetonateBomb(pbomb);
        return;
    }
    QW position = pbomb->GetVelocityVec();
    float distance = LaneX(SqrtX(SquaredLength(position)));
    int withinRadius = distance < pbomb->speedMin;
    if (withinRadius) {
        DetonateBomb(pbomb);
        return;
    }
    if (pbomb->fCustom != 0)
        UpdateBombCustomXps(pbomb);
}
