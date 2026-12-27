// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "alloc.h"
#include "lo.h"
#include "guard.h"
#include "stackframe.h"

struct LSG;
struct SO;

extern "C" {
extern char B_003DD490;
extern QW D_002BDBF0[1];
void *AllocateBackMemory(ALLOCREQ *);
QW ConvertAloPos(LO *from, LO *to, QW position);
struct GEOM;
int FFilterSensorSight(SENSOR *psensor, GEOM *pgeom);
struct GEOM;
int FFilterSensorBasic(SENSOR* psensor, GEOM* pgeom);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, SO ***);
SO *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int grf, QW start, QW end, int cpso, SO **apso, LSG *plsg);
}

// Whether something stands between the sensor and every probe point of the object.
extern "C" int FSensorSightBlocked(SENSOR *psensor, LO *plo)
{
    CSTACKFRAME frame;
    ALLOCREQ req;
    int cpso;
    SO **apso;
    CStackFrame_Construct(&frame);
    int iposProbe = 0;
    QW *aposLocal = D_002BDBF0;
    QW posSensor = func_00153E60(psensor);
    ALLOCREQ *preq = &req;
    preq->cb = sizeof(QW);
    preq->cbAlign = 0x10;
    QW *aposWorld = (QW *)AllocateBackMemory(preq);
    QW posMin, posMax;
    posMin = posMax = posSensor;
    for (; iposProbe < 1; iposProbe++) {
        QW posWorld = ConvertAloPos(plo, 0, aposLocal[iposProbe]);
        aposWorld[iposProbe] = posWorld;
        posMin = VectorMiniXyz(posMin, posWorld);
        posMax = VectorMaxXyz(posMax, posWorld);
    }
    void *pfnfilter = (void *)FFilterSensorSight;
    if (psensor->grfSensing & 4)
        pfnfilter = (void *)FFilterSensorBasic;
    bevy_camera_follow_push_out(&B_003DD490, posMin, posMax, pfnfilter, psensor, &cpso, &apso);
    int ipos = 0;
    int fMore;
    while ((fMore = ipos < 1)) {
        if (!PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posSensor, aposWorld[ipos], cpso, apso, 0))
            break;
        ipos++;
    }
    CStackFrame_Destructor(&frame, 2);
    return !fMore;
}
