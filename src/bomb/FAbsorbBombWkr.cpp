// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "bomb.h"
#include "wkr.h"
#include "bomb_api.h"
#define CID_BOMB 0x4F

extern "C" {
int FAbsorbSoWkr(SO *, WKR *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
void PrimeBomb__FP4BOMBf(BOMB *, float);
extern QW g_2a2dc0;

static inline void NormalizeOrFallback(QW *presult, QW *pvector, QW fallback)
{
    QW velocity = *pvector;
    QW length = SqrtX(SquaredLength(velocity));
    if (LaneX(length) < 0.0001f)
        length = fallback;
    else
        length = ScaleByReciprocalX(velocity, length);
    *presult = length;
}

int FAbsorbBombWkr(BOMB *pbomb, WKR *pwkr)
{
    if (pbomb->field_0x150 == 1)
        return 0;
    int fAbsorbed = FAbsorbSoWkr(pbomb, pwkr);
    if (fAbsorbed != 0) {
        if (pwkr->flags & 8) {
            VECTOR direction;
            NormalizeOrFallback((QW *)&direction, &pwkr->vel, g_2a2dc0);
            PrepareBombDetonation(pbomb, PosLoWorld(pbomb), *(QW *)&direction);
            if (FIsBasicDerivedFrom(pwkr->psoSource, CID_BOMB) != 0)
                PrimeBomb__FP4BOMBf(pbomb, 0.25f);
            else
                PrimeBomb__FP4BOMBf(pbomb, 0.0f);
        }
    }
    return fAbsorbed;
}
}
