// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "guard.h"
#include "so.h"
#include "xf.h"
#include "stepguard.h"
#include "asega.h"
extern "C" void PostLoLoad(LO *plo);
extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void BindAnimref(ANIMREF *, STEPGUARD *);
XF *func_001F4C58(SO *pso, int oid, int dof);
ASEGEVENT *PeaFindAsegLabel(ASEG *, int);
void PredictAsegEffect(float, void *, void *, void *, void *, float, void *, int);
}
extern "C" void PostGuardAimLoad(AIMSTATE *paim)
{
    PostLoLoad(paim);
    SO *pguard = paim->psoParent;
    while (pguard != 0 && !FIsBasicDerivedFrom(pguard, CID_STEPGUARD))
        pguard = pguard->psoParent;
    paim->pguard = (STEPGUARD *)pguard;
    ANIMREF *panimref = &paim->animref;
    BindAnimref(panimref, paim->pguard);
    if (paim->oid != 0x2CC)
        paim->panimref = panimref;
    if (paim->oidA != -1) {
        MATRIX4 mat;
        paim->pxfA = func_001F4C58(paim->pguard, paim->oidA, 6);
        paim->pxfB = func_001F4C58(paim->pguard, paim->oidB, 6);
        void *paseg = paim->animref.pdata;
        PredictAsegEffect(PeaFindAsegLabel((ASEG *)paseg, paim->oidLabel)->tLocal, paseg, paim->pguard, paim->pxfB, paim->pxfA->pxfParent, 1.0f, &mat, 0);
        paim->vecRest = mat.row[3];
    }
}
