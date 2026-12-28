// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alo.h"
#include "sma.h"
struct SW;
extern "C" int OidFromSmKind(void *pmgr, unsigned index);
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" void PsmaApplySmInternal_thunk(SM *, ALO *, int, int, SMA **);
extern "C" SW g_sw;
extern "C" char g_sndsystem;

extern "C" void RetainAloSmKinds(ALO *alo, unsigned grf, int fPose)
{
    int *refs = alo->arefSmKind;
    for (int kind = 0; kind < 6; kind++) {
        unsigned bit;
        if ((unsigned)kind >= 6u)
            bit = 0;
        else
            bit = 1u << kind;
        if ((grf & bit) == 0)
            continue;
        if (++refs[kind] >= 2)
            continue;
        int oid = OidFromSmKind(&g_sndsystem, kind);
        SM *sm = (SM *)PloFindSwObject_thunk(&g_sw, 4, oid, alo);
        if (sm == 0)
            continue;
        SMA *sma = PsmaFindSm__FP2SMP3ALO(sm, alo);
        if (sma == 0)
            PsmaApplySmInternal_thunk(sm, alo, -1, 9, &sma);
    }
}
