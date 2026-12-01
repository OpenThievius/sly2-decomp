// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
#include "so.h"
#include "phys.h"
#include "crv.h"
#include "step.h"
#include "matrix3q.h"
#include "vu0inline.h"

struct PATHZONE;
struct LINK {
    u8 unknown_0x0[0x10];
    /* 0x10 */ struct PATHZONE *pzone;
};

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
    union { QW q; VECTOR v; } posHolder;
    *(QW *)((char *)self + 0x50) = PosLoWorld(self->ploLeader);
    if (FIsBasicDerivedFrom(self->ploLeader, 0x33)) {
        STEP *leader = (STEP *)self->ploLeader;
        MATRIX3Q rotation = LoadRotateMatrixRad(g_2a2dc0, *(float *)((char *)leader + 0x1A8));
        QW row0 = rotation.row[0];
        QW row1 = rotation.row[1];
        QW row2 = rotation.row[2];
        QW velocity = TransformVector(leader->velGoal, row0, row1, row2);
        rows.row[0] = row0;
        rows.row[1] = row1;
        rows.row[2] = row2;
        posHolder.q = ScaleAddX(*(QW *)((char *)self + 0x50), velocity, VectorHolderFromFloat(-*(float *)((char *)self + 0x68)).m_q);
    } else {
        MATRIX3Q *pmat = PmatLoWorld(self->ploLeader);
        QW posSelf = *(QW *)((char *)self + 0x50);
        rows = *pmat;
        posHolder.q = ScaleAddX(posSelf, self->ploLeader->GetVelocityVec(), VectorHolderLoadWord((u32 *)((char *)self + 0x68)).m_q);
    }
    QW offset = TransformVector(*(QW *)((char *)self + 0x40), rows.row[0], rows.row[1], rows.row[2]);
    STEP *owner = self->pstep;
    posHolder.q = VectorAdd(posHolder.q, offset);
    CRV *crv = (CRV *)owner->pcrv;
    PATHZONE *zone = 0;
    if (((SO *)owner)->pphys) {
        LINK *plink = (LINK *)((SO *)owner)->pphys->plink;
        if (plink)
            zone = plink->pzone;
    }
    QW posOwner = PosLoWorld(owner);
    if (!zone) {
        crv->ccv = 2;
        crv->apos[0] = posOwner;
        crv->apos[1] = posHolder.q;
        MeasureCrv(crv);
    } else if (GoalPartnerFollow_PpathzoneTarget(self) != zone) {
        FFindPathzoneCrv(zone, posOwner, posOwner, crv);
    } else {
        if (!FFindPathzoneCrv(zone, posOwner, posHolder.q, crv))
            FFindPathzoneCrv(zone, posOwner, posOwner, crv);
    }
    GoalFollowCrv_SetCrv(self->pgoalChild, crv, 0);
}
