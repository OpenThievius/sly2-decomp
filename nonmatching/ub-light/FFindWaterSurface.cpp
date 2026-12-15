// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "so.h"
#include "alloc.h"
#include "lsg.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct SO;
struct GEOM;
extern "C" {
extern QW g_2a2dd0;
QW PosLoWorld(void *);
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
int CpartCollectAlo(SO *, int (*)(void *, GEOM *), void *, GEOM **);
int ClsgClipEdgeToObjects(QW, QW, int, GEOM **, int, LSG *);
int func_00229D60(void *, GEOM *);
}
extern "C" int FFindWaterSurface(JT *jt, SO *water, QW *surface)
{
    union Point { QW q; float f[4]; } origin, low, high;
    origin.q = g_2a2dd0;
    QW position = PosLoWorld(jt);
    low.q = VectorSub(position, origin.q);
    high.q = low.q;
    low.f[2] += jt->field_0x1098;
    high.f[2] += jt->field_0x109C;
    LSG contacts[16];
    ALLOCREQ request;
    int frame;
    CStackFrame_Construct(&frame);
    request.cb = water->cgeom * sizeof(GEOM *);
    request.cbAlign = 16;
    GEOM **parts = (GEOM **)PvAllocStackImpl__Fi(&request);
    int count = CpartCollectAlo(water, func_00229D60, 0, parts);
    int found = ClsgClipEdgeToObjects(high.q, low.q, count, parts, 16, contacts);
    if (found) {
        *surface = VectorAdd(contacts[0].apos[0], origin.q);
        CStackFrame_Destructor(&frame, 2);
        return 1;
    }
    CStackFrame_Destructor(&frame, 2);
    return 0;
}
