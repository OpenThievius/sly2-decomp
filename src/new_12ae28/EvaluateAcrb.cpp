// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "acr.h"
extern "C" int IkeyFindAcrb(ACRB *, float);
extern "C" void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
extern "C" void EvaluateAcrb(ACRB *pacrb, float t, float svt, QW *pvecPos, QW *pvecVel)
{
    QW posPrev;
    QW posNext;
    int ikey = IkeyFindAcrb(pacrb, t);
    /* the key as an address: as a typed pointer the previous key's address is shared and the loads move (scores 10, 20) */
    sptr pkey = ikey * 0x30 + (sptr)pacrb->akey;
    *(VECTOR3 *)&posPrev = *(VECTOR3 *)(pkey - 0x30);
    *(VECTOR3 *)&posNext = *(VECTOR3 *)pkey;
    float tPrev = ((KEYB *)(pkey - 0x30))->t;
    EvaluateBezierPos__FfffP6VECTORN63(((KEYB *)pkey)->t - tPrev, t - tPrev, svt, posPrev, ((KEYB *)pkey)[-1].out, posNext, ((KEYB *)pkey)->in, pvecPos, pvecVel, 0);
}
