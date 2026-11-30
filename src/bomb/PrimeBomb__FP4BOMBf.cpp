// 0x13B5C8 PrimeBomb__FP4BOMBf
#include "bomb.h"
#include "clock.h"


void PrimeBomb(BOMB* arg0, float dt)
{
    float tDetonate = arg0->tDetonate;
    float tPrimed = g_2dded0.t + dt;
    arg0->tDetonate = (tDetonate < tPrimed) ? tDetonate : tPrimed;
}
