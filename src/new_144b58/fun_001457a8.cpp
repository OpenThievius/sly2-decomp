// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
#include "so.h"
#include "phys.h"
#include "crv.h"
#include "step.h"
#include "link.h"
#include "matrix3q.h"
#include "vu0inline.h"

struct PATHZONE;

extern "C" {
QW PosLoWorld(void *);
MATRIX3Q *PmatLoWorld(void *);
int FIsBasicDerivedFrom(void *, int);
MATRIX3Q LoadRotateMatrixRad(QW, float);
void MeasureCrv(void *);
PATHZONE *GoalPartnerFollow_PpathzoneTarget(void *);
int FFindPathzoneCrv(PATHZONE *, QW, QW, CRV *);
void GoalFollowCrv_SetCrv(void *, CRV *, int);
extern QW g_2a2dc0;
}

extern "C" void func_001457A8(GOALPARTNERFOLLOW *self)
{
    MATRIX3Q rows;
    union { QW q; VECTOR v; } position;
    *(QW *)((char *)self + 0x50) = PosLoWorld(self->ploLeader);
    if (FIsBasicDerivedFrom(self->ploLeader, 0x33)) {
        STEP *leader = (STEP *)self->ploLeader;
        {
            MATRIX3Q rotation = LoadRotateMatrixRad(g_2a2dc0, leader->radHeading);
            rows.row[0] = rotation.row[0];
            rows.row[1] = rotation.row[1];
            rows.row[2] = rotation.row[2];
        }
        union VU_SCALE { QW q; VECTOR v; } behind;
        behind.q = VectorFromFloat(-*(float *)((char *)self + 0x68));
        position.q = ScaleAddX(*(QW *)((char *)self + 0x50), TransformVector(leader->velGoal, rows.row[0], rows.row[1], rows.row[2]), behind.q);
    } else {
        rows = *PmatLoWorld(self->ploLeader);
        QW posLeader = *(QW *)((char *)self + 0x50);
        VectorHolder behind = VectorHolderLoadWord((u32 *)((char *)self + 0x68));
        position.q = ScaleAddXScaleFirst(posLeader, self->ploLeader->GetVelocityVec(), behind.m_q);
    }
    position.q = VectorAdd(position.q, TransformVector(*(QW *)((char *)self + 0x40), rows.row[0], rows.row[1], rows.row[2]));
    STEP *owner = self->pstep;
    CRV *crv = (CRV *)owner->pcrv;
    LINK *plink = 0;
    if (((SO *)owner)->pphys)
        plink = ((SO *)owner)->pphys->plink;
    PATHZONE *zone = 0;
    if (plink)
        zone = plink->zone;
    QW posOwner = PosLoWorld(owner);
    if (!zone) {
        crv->ccv = 2;
        crv->apos[0] = posOwner;
        crv->apos[1] = position.q;
        MeasureCrv(crv);
    } else if (GoalPartnerFollow_PpathzoneTarget(self) != zone) {
        FFindPathzoneCrv(zone, posOwner, posOwner, crv);
    } else {
        if (!FFindPathzoneCrv(zone, posOwner, position.q, crv))
            FFindPathzoneCrv(zone, posOwner, posOwner, crv);
    }
    GoalFollowCrv_SetCrv(self->pgoalChild, crv, 0);
}
