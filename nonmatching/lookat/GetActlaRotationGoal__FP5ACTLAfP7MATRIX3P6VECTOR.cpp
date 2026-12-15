// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "clock.h"
#include "sw.h"
#include "vu0inline.h"
extern "C" {
extern SW B_003DD490;
extern QW g_2a2dd0;
extern float D_002A45A8;
LO *PloFindSwObject_thunk(SW *, int, int, void *);
LO *func_001C4AF8(SW *, QW);
QW PosLoWorld(LO *);
QW ConvertXfVec(int, XF *, QW);
void CalculateVectorPanTilt__FP6VECTORPfT1(QW, float *, float *);
void ResortXfActList(ALO *, XF *);
}
extern "C" void GetActlaRotationGoal__FP5ACTLAfP7MATRIX3P6VECTOR(ACT2 *self)
{
    ACT *act = &self->act;
    if (!self->ploTarget && self->oidTarget != -1)
        self->ploTarget = PloFindSwObject_thunk(&B_003DD490, 0x104, self->oidTarget, act->palo);
    QW origin = self->act.pxf->matWorld.row[3];
    LO *target = self->ploTarget;
    if (!target)
        target = func_001C4AF8(&B_003DD490, origin);
    float distance = D_002A45A8;
    QW relative;
    if (target) {
        relative = VectorSub(PosLoWorld(target), origin);
        distance = LaneXMoved(SqrtX(SquaredLength(relative)));
    }
    int priority = self->sLookat < distance ? self->priorityRest : self->priorityLookat;
    if (priority != act->priority) {
        act->priority = priority;
        ResortXfActList(act->palo, self->act.pxf);
        ACT *first = self->act.pxf->pactFirst;
        if (first != act) {
            CallActvtEntry(first, &((ACTVT *)first->vtable)->slot4);
            return;
        }
    }
    QW pos, vel;
    if (self->sLookat < distance) {
        pos = self->posTarget;
        vel = g_2a2dd0;
        self->fTracking = 0;
    } else {
        float pan, tilt;
        CalculateVectorPanTilt__FP6VECTORPfT1(ConvertXfVec(0, self->act.pxf->pxfParent, relative), &pan, &tilt);
        pan = self->clqPan.g0 + pan * (self->clqPan.g1 + pan * self->clqPan.g2);
        if (pan < self->lmPan.gMin)
            pan = self->lmPan.gMin;
        else if (self->lmPan.gMax < pan)
            pan = self->lmPan.gMax;
        tilt = self->clqTilt.g0 + tilt * (self->clqTilt.g1 + tilt * self->clqTilt.g2);
        if (tilt < self->lmTilt.gMin)
            tilt = self->lmTilt.gMin;
        else if (self->lmTilt.gMax < tilt)
            tilt = self->lmTilt.gMax;
        VECTOR goal;
        goal.x = 0;
        goal.y = -tilt;
        goal.z = pan;
        goal.w = 0;
        pos = *(QW *)&goal;
        if (self->fTracking)
            vel = ScaleByReciprocalX(VectorSub(pos, self->act.pxf->posGoal), VectorHolderFromMemory(g_2dded0.dt).m_q);
        else
            vel = g_2a2dd0;
        self->fTracking = 1;
    }
    self->act.pxf->posGoal = pos;
    self->act.pxf->velGoal = vel;
    self->act.pxf->sub = 3;
}
