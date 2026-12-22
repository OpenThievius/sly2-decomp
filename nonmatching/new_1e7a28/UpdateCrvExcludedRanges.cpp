// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"
#include "crv.h"
#include "lsg.h"
#include "pathzone.h"
#include "sw.h"

union VU_VECTOR { QW q; VECTOR v; };

struct RANGE { float lo; float hi; };

/* the excluded ranges of a curve (0x9C bytes: EnsureCrvExcludedRanges allocates it): BuildCrvExcludedRanges finds the fixed ones and the
   pathzones the curve crosses, UpdateCrvExcludedRanges adds the ones the obstacles in those pathzones cover */
struct CRVEX {
    /* 0x0 */ CRV *pcrv;
    /* 0x4 */ s32 crangeFixed;
    /* 0x8 */ RANGE *arangeFixed;
    /* 0xC */ s32 crange;
    /* 0x10 */ RANGE arange[16];
    /* 0x90 */ s32 cpathzone;
    /* 0x94 */ PATHZONE **appathzone;
    /* 0x98 */ s32 stamp;
};

extern SW B_003DD490;
extern float g_2c367c;

extern "C" float SMinCrv(CRV *);
extern "C" float SMaxCrv(CRV *);
extern "C" void GetPathPosFromS(CRV *, float, VECTOR *, int);
extern "C" void *PobstacleFindAtPos(QW pos);
extern "C" int func_001BD560(void *pobstacle, CRV *pcrv, float s, int fForward, VECTOR *pposHit, float *psHit);
extern "C" int ClsgMergeAlsg(int, LSG *, int, LSG *, int, LSG *, int);

extern "C" void UpdateCrvExcludedRanges(CRVEX *pex)
{
    VU_VECTOR pos;
    LSG alsgFixed[16];
    LSG alsg[16];
    float sLo;
    float sHi;
    int ipathzone;

    for (ipathzone = 0; ipathzone < pex->cpathzone; ipathzone++) {
        if (pex->stamp < pex->appathzone[ipathzone]->stamp)
            break;
    }
    if (ipathzone >= pex->cpathzone)
        return;

    RANGE *arange = pex->arange;
    int crange = 0;
    float sMin = SMinCrv(pex->pcrv);
    float sMax = SMaxCrv(pex->pcrv);
    RANGE *arangeFixed = pex->arangeFixed;
    int crangeFixed = pex->crangeFixed;

    for (float s = sMin; s < sMax; s += g_2c367c) {
        GetPathPosFromS(pex->pcrv, s, &pos.v, 0);
        void *pobstacle = PobstacleFindAtPos(pos.q);
        if (pobstacle) {
            int fClosed = pex->pcrv->closed;
            pex->pcrv->closed = 0;
            if (func_001BD560(pobstacle, pex->pcrv, s, 0, 0, &sLo) == 3)
                sLo = sMin;
            if (func_001BD560(pobstacle, pex->pcrv, s, 1, 0, &sHi) == 3)
                sHi = sMax;
            pex->pcrv->closed = fClosed;

            RANGE *prange = arange + crange;
            int fNew = 1;
            while (arange < prange) {
                RANGE *prangePrev = prange - 1;
                if (prangePrev->hi < sLo)
                    break;
                prange = prangePrev;
                if (prangePrev->lo < sLo) {
                    fNew = 0;
                    break;
                }
            }
            int irange = prange - arange;
            crange = irange + 1;
            if ((unsigned int)crange > 16)
                crange = irange;
            if (fNew)
                prange->lo = sLo;
            prange->hi = sHi;
            s = sHi;
        }
    }

    for (int irange = 0; irange < crangeFixed; irange++) {
        LSG *plsg = &alsgFixed[irange];
        memset(plsg, 0, sizeof(LSG));
        plsg->as[0] = arangeFixed[irange].lo;
        plsg->as[1] = arangeFixed[irange].hi;
    }
    for (int irange = 0; irange < crange; irange++) {
        LSG *plsg = &alsg[irange];
        memset(plsg, 0, sizeof(LSG));
        plsg->as[0] = arange[irange].lo;
        plsg->as[1] = arange[irange].hi;
    }

    int crangeMerged = ClsgMergeAlsg(crange, alsg, crangeFixed, alsgFixed, 16, alsg, 0);
    RANGE *prangeFirst = pex->arange;
    for (int irange = 0; irange < crangeMerged; irange++) {
        LSG *plsg = &alsg[irange];
        arange[irange].lo = plsg->as[0];
        arange[irange].hi = plsg->as[1];
    }

    if (crangeMerged >= 2 && pex->pcrv->closed && prangeFirst->lo == sMin && prangeFirst[crangeMerged - 1].hi == sMax) {
        prangeFirst->lo = prangeFirst[crangeMerged - 1].lo - sMax;
        prangeFirst[crangeMerged - 1].hi = prangeFirst->hi + sMax;
    }
    pex->crange = crangeMerged;
    pex->stamp = ++B_003DD490.stamp;
}
