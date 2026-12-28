// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "lo.h"
#include "so.h"
#include "xf.h"
#include "murray.h"
#include "carry.h"
#include "asega.h"
#include "iklimb.h"
#include "stepguard.h"
struct GADGETSTATE { u8 unknown_0x0[0x1C]; int flag; };
extern "C" {
void ReleaseAct(void *);
void AttachLo(LO *plo, LO *ploParent, int grf);
void SetSoCnstrForce(SO *pso, int cnstr);
void SetSoNoXpsAll(SO *pso, s32 fNoXps);
ASEGEVENT *PeaFindAsegLabel(ASEG *paseg, int id);
void PredictXfTransform(void *pxfFirst, void *pxfLast, float dt, float *pmat, float *pmatRate);
void ConvertAloMat(QW *, void *, int, QW *);
void GetMurrayCarryPose(MURRAY *const pmurray, XF *pxfRef, const MATRIX4 *pmat, QW *peul, QW *ppos);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void PostGuardStunCommand(void *, void *);
void CalcMurrayThrow(MURRAY *pmurray, QW posTarget, float *ptRelease, float *pdt, QW *pvelStart, QW *pvelEnd);
int CreateXfActval(void *, void *, int, QW, QW, float);
QW ConvertXfVec(XF *, XF *, QW);
int CreateXfAct1(void *, void *, int, int, int, QW);
int CreateXfActref(void *, XF *, int, void *);
int CreateXfActrel(void *, void *, int, int, void *, QW *);
void NotifyGuardLifted(STEPGUARD *pguard);
void DetachMurrayObject(MURRAY *pmurray);
void SetMurrayState(MURRAY *pmurray, int state);
extern float RO_002C0A3C, RO_002C0A40;
extern QW RO_002A2D30;
void SetMurrayLiftState(MURRAY *self, int state)
{
    if (self->field_0x1450 == state) return;
    if (self->field_0x1450 == 1) {
        ReleaseAct(&self->field_0x13FC);
        ReleaseAct(&self->field_0x1400);
    }
    self->field_0x1450 = state;
    self->field_0x1454 = g_2dded0.t;
    QW aq[8];
    float dt;
    switch (state) {
    case 0:
        self->field_0x1448 = 0;
        break;
    case 1: {
        SO *so;
        if (self->ploCarried && (so = ((CARRY *)self->ploCarried)->pso, ((int)(so->grfo >> 60) & 1))) {
            SetSoCnstrForce(so, 0);
            self->field_0x1404 = so->pxfLinear->kind;
            self->field_0x1408 = so->pxfAngular->kind;
            AttachLo(so, 0, 0xF);
            SetSoNoXpsAll(so, 1);
            ASEGEVENT *ptRelease = PeaFindAsegLabel(((ASEGA *)self->field_0x1030)->paseg, 0x1C7);
            dt = (ptRelease->tLocal - ((ASEGA *)self->field_0x1030)->tLocal) / ((ASEGA *)self->field_0x1030)->svtLocal;
            PredictXfTransform(self->field_0x13EC->pxfRoot, self->pxfRoot, dt, (float *)aq, 0);
            ConvertAloMat(&aq[4], self, 0, aq);
            aq[0] = aq[4]; aq[1] = aq[5]; aq[2] = aq[6]; aq[3] = aq[7];
            GetMurrayCarryPose(self, 0, (const MATRIX4 *)aq, &aq[4], &aq[5]);
            if (FIsBasicDerivedFrom(so, CID_STEPGUARD)) PostGuardStunCommand(so, self);
            CalcMurrayThrow(self, aq[5], &ptRelease->tLocal, &dt, &aq[6], &aq[7]);
            self->field_0x13FC = CreateXfActval(so, so->pxfLinear, 5, aq[5], aq[7], g_2dded0.t + dt);
            so->Slot35(ConvertXfVec(so->pxfLinear->pxfParent, 0, aq[6]));
            self->field_0x1400 = CreateXfAct1(so, so->pxfAngular, 5, 7, 2, aq[4]);
        } else {
            goto detach;
        }
        break;
    }
    case 2: {
        SO *so;
        if (self->ploCarried == 0 || (so = ((CARRY *)self->ploCarried)->pso, ((int)(so->grfo >> 60) & 1) == 0)) {
detach:
            DetachMurrayObject(self);
            self->ploCarried = 0;
            SetMurrayState(self, MURRAYS_Stand);
        } else {
            SO *held = self->field_0x13EC;
            AttachLo(so, held, 0xF);
            SetSoNoXpsAll(so, 1);
            GetMurrayCarryPose(self, held->pxfRoot, (const MATRIX4 *)&RO_002A2D30, &aq[1], &aq[0]);
            self->field_0x13F8 = CreateXfAct1(so, so->pxfAngular, 5, 7, 2, aq[1]);
            self->field_0x13F4 = CreateXfAct1(so, so->pxfLinear, 5, 7, 2, aq[0]);
            LO *ploReachA = ((CARRY *)self->ploCarried)->ploLimbA;
            if (ploReachA) {
                IKLIMB *pik = self->pikLimbA;
                pik->xf0 = (XF *)ploReachA->Slot32(&aq[2]);
                pik->posTarget = aq[5];
                pik->radTwist = RO_002C0A3C;
                self->field_0x1618 = CreateXfActref(self, pik->pxfUpper, 5, pik);
                self->field_0x161C = CreateXfActref(self, pik->pxfLower, 5, pik);
                self->field_0x1604 = CreateXfActrel(self, self->field_0x15F4, 5, 5, pik->xf0, &aq[2]);
            }
            LO *ploReachB = ((CARRY *)self->ploCarried)->ploLimbB;
            if (ploReachB) {
                IKLIMB *pik = self->pikLimbB;
                pik->xf0 = (XF *)ploReachB->Slot32(&aq[2]);
                pik->posTarget = aq[5];
                pik->radTwist = RO_002C0A40;
                self->field_0x1620 = CreateXfActref(self, pik->pxfUpper, 5, pik);
                self->field_0x1624 = CreateXfActref(self, pik->pxfLower, 5, pik);
                self->field_0x160C = CreateXfActrel(self, self->field_0x15FC, 5, 5, pik->xf0, &aq[2]);
            }
            if (FIsBasicDerivedFrom(so, CID_STEPGUARD)) NotifyGuardLifted((STEPGUARD *)so);
            VECTOR *pvel = (VECTOR *)&self->velGoal;
            pvel->z = 0.0f;
            pvel->y = 0.0f;
            pvel->x = 0.0f;
        }
        break;
    }
    }
    switch (self->field_0x1450) {
    case 0:
    case 1:
        ((GADGETSTATE *)self->field_0x1088)->flag = 1;
        break;
    default:
        ((GADGETSTATE *)self->field_0x1088)->flag = 0;
        break;
    }
}
}
