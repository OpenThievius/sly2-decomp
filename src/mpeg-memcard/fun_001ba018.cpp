// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "xf.h"
#include "stepguard.h"
#include "asega.h"
struct SOPROPERTY;
extern "C" void PostGuardLoad(STEPGUARD *guard);
extern "C" void SetSoProperties(SO *pso, int cproperty, const SOPROPERTY *aproperty);
extern "C" ASEGEVENT *PeaFindAsegLabel(ASEG *, int);
extern "C" void PredictAsegEffect(float, float, void *, ZONEGUARD *, void *, XF *, QW *, int);
extern "C" float SetSoMass__FP2SOf(ZONEGUARD *, float);
extern SOPROPERTY D_002C0A50[];

extern "C" void func_001BA018(ZONEGUARD *pguard)
{
    QW arow[4];
    PostGuardLoad(pguard);
    SetSoProperties(pguard, 3, D_002C0A50);
    ASEGEVENT *ptLabel = PeaFindAsegLabel((ASEG *)pguard->pasegLook, 0x5DB);
    PredictAsegEffect(ptLabel->tLocal, 1.0f, pguard->pasegLook, pguard, pguard->pxfPredict, (pguard->pxfLook)->pxfParent, arow, 0);
    XF *pxf = pguard->pxfLook;
    pguard->vecLook = VectorSub(arow[3], pxf->mat.row[3]);
    pguard->animrefLook.kind = 0;
    pguard->animrefLook.grf = 1;
    SetSoMass__FP2SOf(pguard, 0.25f);
}
