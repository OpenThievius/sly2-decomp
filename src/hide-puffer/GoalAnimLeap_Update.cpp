// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "stepguard.h"
#include "sly.h"
#include "goals.h"
#include "act.h"
#include "xf.h"
static inline QW VelocityOf(STEP *player)
{
    return player->GetVelocityVec();
}
union LQ { QW q; float g[4]; };
struct LEAP { QW matrix[4]; LQ pos; LQ vel; LQ target; LQ result; };
extern "C" {
void GoalAnimLeap_SetState(GOALGRAB *, int);
void GoalAnim_Update();
QW PosLoWorld(void *);
void PredictXfTransform(int, int, float, void *, void *);
void func_0017ABC8(GOALGRAB *);
extern float D_FLT_002BE6C8;
extern float D_FLT_002BE6CC;
extern float g_2dded0;
void GoalAnimLeap_Update(GOALGRAB *self) {
    QW vel;
    GoalAnim_Update();
    {
        STEP *player = self->pstep;
        vel = VelocityOf(player);
    }
    int old;
    do {
        old = self->phase;
        s64 state = old;
        switch (old) {
        case 0:
        case 1: {
            STEP *player = (self->pstep);
            if (state != 1 || player->psoSurface == 0) {
                ACTVAL *obj = (ACTVAL *)player->pxfLinear->pactFirst;
                if (obj != self->pact || obj->tGoal < g_2dded0) {
                    GoalAnimLeap_SetState(self, 2);
                } else {
                    if (LaneZInGeneralRegister(vel) < 0.0f && self->phase == 0)
                        GoalAnimLeap_SetState(self, 1);
                    else
                        func_0017ABC8(self);
                }
            } else {
                GoalAnimLeap_SetState(self, 3);
            }
            break;
        }
        case 2:
            if (self->pstep->psoSurface != 0) GoalAnimLeap_SetState(self, 3);
            break;
        case 4:
        case 5: {
            LEAP leap;
            float *clock = &g_2dded0;
            leap.pos.q = PosLoWorld((self->pstep));
            {
                STEP *player = self->pstep;
                leap.vel.q = VelocityOf(player);
            }
            PredictXfTransform((int)((SO *)((SLY *)self->psoHeld)->apartHide[1])->pxfRoot, 0, clock[1], &leap, 0);
            leap.target.q = leap.matrix[3];
            leap.target.g[2] += D_FLT_002BE6C8;
            QW target = leap.target.q;
            QW toTarget = VectorSub(target, PosLoWorld((self->pstep)));
            leap.result.q = ScaleByReciprocalX(toTarget, VectorHolderFromMemory(clock[1]).m_q);
            if (self->phase == 4) {
                if (leap.pos.g[2] < leap.target.g[2] || D_FLT_002BE6CC < clock[0] - self->tPhase) {
                    GoalAnimLeap_SetState(self, 5);
                    break;
                }
                leap.result.g[2] = leap.vel.g[2];
            }
            {
                STEP *player = self->pstep;
                player->Slot35(leap.result.q);
            }
            break;
        }
        case 6:
            if (self->pstep->psoSurface != 0) GoalAnimLeap_SetState(self, -1);
            break;
        }
    } while (self->phase != old);
}
}
