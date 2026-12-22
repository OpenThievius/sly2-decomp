// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "alloc.h"
#include "lo.h"
#include "guard.h"

struct LSG;
struct SO;

extern "C" {
extern char B_003DD490;
extern QW D_002BDBF0[1];
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
QW func_00153E60(SENSOR *);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
QW ConvertAloPos(void *, void *, QW);
int FFilterSensorSight(void *, void *);
int FFilterSensorBasic(void *, void *);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, SO ***);
void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, SO **, LSG *);
}

// Whether something stands between the sensor and every probe point of the object.
extern "C" int FSensorSightBlocked(SENSOR *psensor, LO *plo)
{
    char frame[0x10];
    ALLOCREQ req;
    int cpso;
    SO **apso;
    CStackFrame_Construct(frame);
    int iposLocal = 0;
    QW *aposLocal = D_002BDBF0;
    QW posSensor = func_00153E60(psensor);
    ALLOCREQ *preq = &req;
    preq->cb = sizeof(QW);
    preq->cbAlign = 0x10;
    QW *aposWorld = (QW *)PvAllocStackImpl__Fi(preq);
    QW posMin, posMax;
    posMin = posMax = posSensor;
    for (; iposLocal < 1; iposLocal++) {
        QW posWorld = ConvertAloPos(plo, 0, aposLocal[iposLocal]);
        aposWorld[iposLocal] = posWorld;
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
    CStackFrame_Destructor(frame, 2);
    return !fMore;
}
