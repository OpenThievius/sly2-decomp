// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "bomb.h"
#include "wkr.h"
extern "C" {
int FAbsorbSoWkr(SO *, WKR *);
int FIsBasicDerivedFrom(void *, int);
QW PosLoWorld(void *);
void PrepareBombDetonation(BOMB *, QW, QW);
void PrimeBomb__FP4BOMBf(BOMB *, float);
extern QW g_2a2dc0;

int FAbsorbBombWkr(BOMB *pbomb, WKR *pwkr)
{
    if (pbomb->field_0x150 == 1)
        return 0;
    int fAbsorbed = FAbsorbSoWkr(pbomb, pwkr);
    if (fAbsorbed != 0) {
        if (pwkr->flags & 8) {
            QW velocity = pwkr->vel;
            QW fallback = g_2a2dc0;
            QW length = SqrtX(SquaredLength(velocity));
            VECTOR direction;
            if (LaneX(length) < 0.0001f)
                *(QW *)&direction = fallback;
            else
                *(QW *)&direction = ScaleByReciprocalX(velocity, length);
            PrepareBombDetonation(pbomb, PosLoWorld(pbomb), *(QW *)&direction);
            if (FIsBasicDerivedFrom(*(void **)pwkr, 0x4F) != 0)
                PrimeBomb__FP4BOMBf(pbomb, 0.25f);
            else
                PrimeBomb__FP4BOMBf(pbomb, 0.0f);
        }
    }
    return fAbsorbed;
}
}
