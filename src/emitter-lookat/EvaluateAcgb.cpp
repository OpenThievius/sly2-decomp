// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memory_bez_api.h"
struct KGB { float t; float g; float gSlopeIn; float gSlopeOut; };
struct ACGB { int pad0; int ckgb; KGB *akgb; };
extern "C" void EvaluateAcgb(ACGB *pacgb, float *pg, float *pdg, float t, float svt)
{
    int ikgb;
    for (ikgb = 1; ikgb < pacgb->ckgb; ikgb++) {
        if (t < pacgb->akgb[ikgb].t)
            break;
    }
    KGB *pkgb = (KGB *)(ikgb * sizeof(KGB) + (uptr)pacgb->akgb);
    KGB *pkgbPrev = pkgb - 1;
    EvaluateBezierFloat(pkgb->t - pkgbPrev->t, t - pkgbPrev->t, svt, pkgbPrev->g, pkgbPrev->gSlopeOut, pkgb->g, pkgb->gSlopeIn, pg, pdg);
}
