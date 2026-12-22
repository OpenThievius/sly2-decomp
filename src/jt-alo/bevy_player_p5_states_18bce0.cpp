// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "joy.h"
#include "vu0inline.h"

struct CRV;
struct CONSTR;
struct XMG;
struct BLENDENT;

/* The words of Sly this function reads that sly.h does not have: the two foot XMGs (UpdateJtStand's local view has them too) and
   the arc length that goes with the pipe or hang target at 0x1854. */
struct SLYTARGETVIEW {
    u8 unknown_0x0[0x1520];
    /* 0x1520 */ u8 xmgLeft[0x100];
    /* 0x1620 */ u8 xmgRight[0x100];
    u8 unknown_0x1720[0x1858 - 0x1720];
    /* 0x1858 */ f32 sTarget;
};

/* a class 0x13 object: its state word (GoalJump_Activate reads the same word) */
struct LOCLASS13VIEW {
    u8 unknown_0x0[0x124];
    /* 0x124 */ s32 state;
};

extern "C" {
extern float D_002BF3D4;
extern float D_002BF3D8;
extern float D_FLT_002BF3DC;
void bevy_player_input_from_pad_cm(SLY *);
void SetStepRadTarget(STEP *, float);
void SetRunBlendU(void *, float);
void UpdateRunBlendFootsteps(void *);
void SolvePlainBlendWeights(JT *, BLENDENT *, void *);
void UpdateJtHangPose(SLY *);
void UpdateJtSurfaceWalk(SLY *);
void UpdateJtRide(SLY *);
int FMatchJtXmg(JT *, void *, void *);
void EnsureAloSfx__FP3ALO(SLY *);
int FIsBasicDerivedFrom(void *, int);
void FindCrvClosestPointFromS(CRV *, QW, float, CONSTR *, QW *, QW *, float *, float *);
QW PosLoWorld(LO *);
void FindClosestPointBetweenLineSegments__FP6VECTORN40PfT0(QW, QW, QW, QW, float *, float *, VECTOR *);
void SetJtState(JT *, int, int);
void UpdateJtBalance(SLY *);
}
void UpdateJt(JT *, float);
void UpdateJtStand(JT *);
void RebuildJtXmg(JT *, ALO *, float, ALO *, ACTADJ *, XMG *);

/* Sly's slot 16 (Update): the player's update, the pose of the state he is in, then the test that attaches him to a pipe (class 0xB)
   or a hang target (class 0x13) his bounds touch */
extern "C" void bevy_player_p5_states_18bce0(SLY *self, float dt)
{
    SLYTARGETVIEW *view = (SLYTARGETVIEW *)self;

    UpdateJt(self, dt);
    if ((int)(self->grfo >> 60) & 1) {
        if (self->pjoy)
            bevy_player_input_from_pad_cm(self);
        switch (self->jts) {
        case 1: {
            SetStepRadTarget(self, self->pjoy->radStick);
            SetRunBlendU(self->PvPart1320(), 1.0f);
            UpdateRunBlendFootsteps(self->PvPart1320());
            VectorHolder scale = VectorHolderFromMemory(D_002BF3D4); // retail: lw rX,off(rX); qmtc2.ni rX
            self->velGoal = VectorScaleX(self->velGoal, scale.m_q);
            break;
        }
        case 5:
            if (self->field_0x18D0 == 5) {
                SolvePlainBlendWeights(self, (BLENDENT *)self->blendA, self->field_0x14D0);
                VectorHolder scale = VectorHolderFromMemory(D_002BF3D8); // retail: lw rX,off(rX); qmtc2.ni rX
                self->velGoal = VectorScaleX(self->velGoal, scale.m_q);
                self->uTarget = 1.0f;
            }
            break;
        case 10:
            SolvePlainBlendWeights(self, (BLENDENT *)self->blendB, self->field_0x1BC0);
            break;
        case 0:
            UpdateJtStand(self);
            break;
        case 3:
            UpdateJtHangPose(self);
            break;
        case 12:
            UpdateRunBlendFootsteps(self->PvPart1C30());
            break;
        case 21:
            UpdateJtSurfaceWalk(self);
            break;
        case 22:
            UpdateJtRide(self);
            break;
        case 24:
            if (self->alookat[3]) {
                XMG *left = (XMG *)view->xmgLeft;
                XMG *right = (XMG *)view->xmgRight;
                RebuildJtXmg(self, (ALO *)self->field_0x19D8, D_FLT_002BF3DC, (ALO *)self->field_0x19E0, self->alookat[3], left);
                RebuildJtXmg(self, (ALO *)self->field_0x19D4, D_FLT_002BF3DC, (ALO *)self->field_0x19DC, self->alookat[4], right);
                FMatchJtXmg(self, left, self->alookat[3]);
                FMatchJtXmg(self, right, self->alookat[4]);
            }
            break;
        }
        EnsureAloSfx__FP3ALO(self);
        if (self->jtcs == 0) {
            QW apos[3];
            if (FIsBasicDerivedFrom(self->field_0x1854, 0xB)) {
                CRV *pcrv = (CRV *)self->field_0x1854;
                for (int ibound = 0; ibound < 3; ibound++)
                    FindCrvClosestPointFromS(pcrv, self->abounds[ibound], view->sTarget, 0, &apos[ibound], 0, 0, 0);
            } else {
                if (!FIsBasicDerivedFrom(self->field_0x1854, 0x13))
                    goto done;
                QW pos = PosLoWorld(self->field_0x1854);
                apos[2] = pos;
                apos[1] = pos;
                apos[0] = pos;
            }
            for (int ibound = 1; ibound < self->cbounds; ibound++) {
                float au[2];
                VECTOR normal;
                float distance;
                FindClosestPointBetweenLineSegments__FP6VECTORN40PfT0(self->abounds[ibound - 1], self->abounds[ibound], apos[ibound - 1],
                                                                      apos[ibound], au, &distance, &normal);
                if (distance < self->rBounds) {
                    if (FIsBasicDerivedFrom(self->field_0x1854, 0x13)) {
                        LO *plo = self->field_0x1854;
                        self->ploJtcs = plo;
                        if (((LOCLASS13VIEW *)plo)->state == 3)
                            SetJtState(self, 22, -1);
                        else
                            SetJtState(self, 3, 1);
                    } else {
                        self->field_0xF5C = self->field_0x1854;
                        self->sPipe = view->sTarget;
                        SetJtState(self, 8, -1);
                    }
                    break;
                }
            }
        }
    done:
        UpdateJtBalance(self);
    }
}
