// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "acr.h"
extern "C" int func_0012BB70(ACRBL *, float);
extern "C" void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
extern "C" void func_0012BE68(ACRBL *pacrbl, float t, float svt, QW *pvecPos, QW *pvecVel)
{
    QW posPrev;
    QW posNext;
    int ikey = func_0012BB70(pacrbl, t);
    /* the key as an address: as a typed pointer the previous key's address is shared and the loads move (scores 10, 20) */
    sptr pkey = ikey * 0x20 + (sptr)pacrbl->akey;
    *(VECTOR3 *)&posPrev = *(VECTOR3 *)(pkey - 0x20);
    *(VECTOR3 *)&posNext = *(VECTOR3 *)pkey;
    float tPrev = ((KEYBL *)(pkey - 0x20))->t;
    EvaluateBezierPos__FfffP6VECTORN63(((KEYBL *)pkey)->t - tPrev, t - tPrev, svt, posPrev, ((KEYBL *)pkey)[-1].tan, posNext, ((KEYBL *)pkey)->tan, pvecPos, pvecVel, 0);
}
