// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "mount.h"
extern "C" SW g_sw;
extern "C" QW g_2a2dd0;
struct XF;
struct SO;
extern "C" XF *PxfFindSo(SO *pso, int oid, int dof);
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" void *CreateXfAct1(SO *, void *, int, int, int, QW);
extern "C" void *PsmaApplySm(void *, SO *, int, int);
extern "C" void Mount_BindRecords(MOUNT *pso)
{
    for (int irec = 0; irec < pso->crec; ++irec) {
        MOUNTREC *prec = &pso->arec[irec];
        prec->pxf = PxfFindSo(pso, prec->oidPart, 6);
        prec->plo = PloFindSwObject_thunk(&g_sw, 4, prec->oidObject, pso);
        if (prec->pxf != 0)
            prec->pact = CreateXfAct1(pso, prec->pxf, 0, 7, 2, g_2a2dd0);
        if (prec->plo != 0)
            prec->psma = PsmaApplySm(prec->plo, pso, -1, 0);
    }
}
