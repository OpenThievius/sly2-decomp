// SPDX-License-Identifier: GPL-3.0-or-later
#include "bomb.h"
#include "clock.h"

void PrimeBomb(BOMB *pbomb, float dt)
{
    float tDetonate = pbomb->tDetonate;
    float tPrimed = g_2dded0.t + dt;
    pbomb->tDetonate = (tDetonate < tPrimed) ? tDetonate : tPrimed;
}
