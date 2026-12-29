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
extern "C" void PredictAsegEffect(ASEG *paseg, ALO *paloRoot, float t, float svt, XF *pxfLeaf, XF *pxfBasis, MATRIX4 *pmat, MATRIX4 *pmatRate);
extern "C" float SetSoMass__FP2SOf(ZONEGUARD *, float);
extern SOPROPERTY g_asopropertyZoneGuard[];

extern "C" void PostZoneGuardLoad(ZONEGUARD *pguard)
{
    QW arow[4];
    PostGuardLoad(pguard);
    SetSoProperties(pguard, 3, g_asopropertyZoneGuard);
    ASEGEVENT *ptLabel = PeaFindAsegLabel((ASEG *)pguard->pasegLook, 0x5DB);
    PredictAsegEffect((ASEG *)pguard->pasegLook, (ALO *)pguard, ptLabel->tLocal, 1.0f, pguard->pxfPredict, (pguard->pxfLook)->pxfParent, (MATRIX4 *)arow, 0);
    XF *pxf = pguard->pxfLook;
    pguard->vecLook = VectorSub(arow[3], pxf->mat.row[3]);
    pguard->animrefLook.kind = 0;
    pguard->animrefLook.grf = 1;
    SetSoMass__FP2SOf(pguard, 0.25f);
}
