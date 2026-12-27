// SPDX-License-Identifier: GPL-3.0-or-later
#include "bomb.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" float g_2dded0;

struct SO;
extern "C" void UpdateSo(SO *pso);
extern "C" void UpdateBombCustomXps(BOMB *);

extern "C" void UpdateBomb__FP4BOMBf(BOMB *pbomb)
{
    UpdateSo(pbomb);
    if (pbomb->tDetonate <= g_2dded0) {
        DetonateBomb(pbomb);
        return;
    }
    QW velocity = pbomb->GetVelocityVec();
    float speed = LaneX(SqrtX(SquaredLength(velocity)));
    int fStopped = speed < pbomb->speedMin;
    if (fStopped) {
        DetonateBomb(pbomb);
        return;
    }
    if (pbomb->fCustom != 0)
        UpdateBombCustomXps(pbomb);
}
