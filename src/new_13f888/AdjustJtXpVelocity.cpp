// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "jt.h"
#include "joy.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "xp.h"
#include "vectorquad.h"
extern SO *g_2e1e40;
extern SO *g_2dd5bc;
extern SO *g_2f7900;
extern "C" {
s32 bevy_player_p4_144068(JT *);
struct SO;
void AdjustSoXpVelocity(SO *pso, int, XPARG *pxp, int, int ixpd);
}
extern "C" void AdjustJtXpVelocity(JT *pjt, s32 a1, XPARG *pxp, s32 a3, s32 ixpd)
{
    VECTORQUAD scale;
    QW velocity = *(QW *)&pxp->velocity;
    SO *psoOther = pxp->pxp->axpd[1 - ixpd].psoRoot;
    if (psoOther == g_2e1e40 || psoOther == g_2dd5bc || psoOther == g_2f7900) {
        if (pjt->pjoy->vjoym != 1 || bevy_player_p4_144068(pjt) != 0) {
            scale.q = VectorFromFloat(0.01f);
            *(QW *)&pxp->velocity = VectorScaleX(velocity, scale.q);
        }
    }
    AdjustSoXpVelocity(pjt, a1, pxp, a3, ixpd);
    *(QW *)&pxp->velocity = velocity;
}
