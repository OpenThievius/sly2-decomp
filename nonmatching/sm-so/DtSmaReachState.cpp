// SPDX-License-Identifier: GPL-3.0-or-later
#include "sma.h"
extern "C" {
extern char B_002DE578;
int FSmaRetracted(SMA *);
int IsmsFindSmRequired__FP2SM3OID(SM *, int);
float GetSuck(void *);
SMT *PsmtChooseSmTowards(SM *, unsigned, int, int, int);
}

extern "C" float DtSmaReachState(SMA *psma, int oid)
{
    float dt = 0.0f;
    if (FSmaRetracted(psma))
        return dt;
    int target = IsmsFindSmRequired__FP2SM3OID(psma->psm, oid);
    int isms;
    ASEGA *pasega = psma->pasega;
    if (pasega == 0) {
        isms = psma->ismsCur;
    } else {
        SMT *psmt = psma->psmt;
        if ((psmt->grfsmt & 2) == 0) {
            float svt = pasega->svtLocal;
            float numerator;
            if (svt < dt)
                numerator = -pasega->tLocal;
            else if (dt < svt)
                numerator = pasega->paseg->tLength - pasega->tLocal;
            else
                return dt;
            dt = numerator / svt;
        }
        isms = psmt->ismsFrom;
        if (isms == psma->ismsCur)
            isms = psmt->ismsTo;
    }
    while (isms != target) {
        SMT *psmt = PsmtChooseSmTowards(psma->psm, psma->grfsmt, isms, target, 1);
        if (psmt == 0)
            break;
        if (psmt->paseg != 0) {
            float suck = GetSuck(&B_002DE578);
            ASEG *paseg = psmt->paseg;
            float svtMin = paseg->lmSpeed.gMin;
            CLQ *poly = &paseg->clqSpeed;
            float scale = poly->g0 + suck * (poly->g1 + suck * poly->g2);
            float svtMax = paseg->lmSpeed.gMax;
            if (scale < svtMin)
                scale = svtMin;
            else if (svtMax < scale)
                scale = svtMax;
            dt += psmt->paseg->tLength / (psmt->paseg->svtMaster * scale);
        }
        int from = psmt->ismsFrom;
        if (from == isms)
            from = psmt->ismsTo;
        isms = from;
    }
    return dt;
}
