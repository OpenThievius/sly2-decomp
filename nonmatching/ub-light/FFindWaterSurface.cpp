// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "vu0inline.h"
struct JT { char pad[0x1098]; float zTop; float zBottom; };
struct ALO { char pad[0xE0]; int cpart; };
extern QW g_2a2dd0;
extern "C" {
QW PosLoWorld(void *);
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
int CpartCollectAlo(ALO *, int (*)(void *, void *), void *, void *);
int ClsgClipEdgeToObjects(QW, QW, int, void *, int, void *);
int func_00229D60(void *, void *);
}
int FFindWaterSurface(JT *pjt, ALO *pwater, QW *pposSurface)
{
    struct { QW zero; float posTo[4]; float posFrom[4]; QW alsg[0x60]; char frame[0x10]; ALLOCREQ req; } l;
    l.zero = g_2a2dd0;
    QW pos = PosLoWorld(pjt);
    char *pframe = l.frame;
    float zTop = pjt->zTop;
    QW difference = VectorSub(pos, l.zero);
    *(QW *)l.posTo = difference;
    *(QW *)l.posFrom = difference;
    l.posFrom[2] += pjt->zBottom;
    l.posTo[2] += zTop;
    CStackFrame_Construct(pframe);
    ALLOCREQ *preq = &l.req;
    preq->cb = pwater->cpart << 2;
    preq->cbAlign = 0x10;
    void *apart = PvAllocStackImpl__Fi(preq);
    int cpart = CpartCollectAlo(pwater, func_00229D60, 0, apart);
    if (!ClsgClipEdgeToObjects(*(QW *)l.posFrom, *(QW *)l.posTo, cpart, apart, 0x10, l.alsg)) {
        CStackFrame_Destructor(pframe, 2);
        return 0;
    }
    *pposSurface = VectorAdd(l.alsg[0], l.zero);
    CStackFrame_Destructor(pframe, 2);
    return 1;
}
