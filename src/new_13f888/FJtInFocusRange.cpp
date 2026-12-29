// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "jt.h"

extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern const float D_002BCC7C;
extern const float D_002BCC80;
extern const float D_002BCC84;
extern const float D_002BCC88;
extern const float D_002BCC8C;
extern const float D_002BCC90;

int FJtInFocusRange(JT *jt, int fWide)
{
    if (jt->focusMode != 4 || jt->focusKind == 3)
        return 0;
    float range;
    if (FIsBasicDerivedFrom((BASIC *)jt->pguardBest, 0x3A))
        range = D_002BCC7C;
    else
        range = D_002BCC80;
    float dzLow = D_002BCC84;
    float dzHigh = D_002BCC88;
    if (fWide) {
        range += D_002BCC8C;
        dzLow -= D_002BCC90;
        dzHigh += D_002BCC90;
    }
    QW posObj = PosLoWorld((LO *)jt->pguardBest);
    union {
        QW q;
        float f[4];
    } delta;
    delta.q = VectorSub(posObj, PosLoWorld(jt));
    float horizontal = LaneX(SqrtX(SquaredLengthXy(delta.q)));
    return horizontal < range && dzLow < delta.f[2] && delta.f[2] < dzHigh;
}
