// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "stepguard.h"
#include "sly.h"
#include "goals.h"
#include "act.h"
#include "xf.h"
#include "clock.h"
static inline QW VelocityOf(STEP *pstep)
{
    return pstep->GetVelocityVec();
}
union LQ { QW q; float g[4]; };
struct LEAP { QW matrix[4]; LQ pos; LQ vel; LQ target; LQ result; };
extern "C" {
void GoalAnimLeap_SetState(GOALGRAB *, int);
void GoalAnim_Update();
struct LO;
s128 PosLoWorld(LO *plo);
void PredictXfTransform(int, int, float, void *, void *);
void GoalAnimLeap_UpdateAct(GOALGRAB *);
extern float D_FLT_002BE6C8;
extern float D_FLT_002BE6CC;
void GoalAnimLeap_Update(GOALGRAB *pgoal) {
    QW vel;
    GoalAnim_Update();
    {
        STEP *pstep = pgoal->pstep;
        vel = VelocityOf(pstep);
    }
    int phase;
    do {
        phase = pgoal->phase;
        s64 state = phase;
        switch (phase) {
        case 0:
        case 1: {
            STEP *pstep = pgoal->pstep;
            if (state != 1 || pstep->psoSurface == 0) {
                ACTVAL *pact = (ACTVAL *)pstep->pxfLinear->pactFirst;
                if (pact != pgoal->pact || pact->tGoal < g_2dded0.t) {
                    GoalAnimLeap_SetState(pgoal, 2);
                } else {
                    if (LaneZInGeneralRegister(vel) < 0.0f && pgoal->phase == 0)
                        GoalAnimLeap_SetState(pgoal, 1);
                    else
                        GoalAnimLeap_UpdateAct(pgoal);
                }
            } else {
                GoalAnimLeap_SetState(pgoal, 3);
            }
            break;
        }
        case 2:
            if (pgoal->pstep->psoSurface != 0) GoalAnimLeap_SetState(pgoal, 3);
            break;
        case 4:
        case 5: {
            LEAP leap;
            CLOCK *pclock = &g_2dded0;
            leap.pos.q = PosLoWorld(pgoal->pstep);
            {
                STEP *pstep = pgoal->pstep;
                leap.vel.q = VelocityOf(pstep);
            }
            PredictXfTransform((int)((SO *)((SLY *)pgoal->psoHeld)->apartHide[1])->pxfRoot, 0, pclock->dt, &leap, 0);
            leap.target.q = leap.matrix[3];
            leap.target.g[2] += D_FLT_002BE6C8;
            QW target = leap.target.q;
            QW toTarget = VectorSub(target, PosLoWorld(pgoal->pstep));
            leap.result.q = ScaleByReciprocalX(toTarget, VectorHolderFromMemory(pclock->dt).m_q);
            if (pgoal->phase == 4) {
                if (leap.pos.g[2] < leap.target.g[2] || D_FLT_002BE6CC < pclock->t - pgoal->tPhase) {
                    GoalAnimLeap_SetState(pgoal, 5);
                    break;
                }
                leap.result.g[2] = leap.vel.g[2];
            }
            {
                STEP *pstep = pgoal->pstep;
                pstep->Slot35(leap.result.q);
            }
            break;
        }
        case 6:
            if (pgoal->pstep->psoSurface != 0) GoalAnimLeap_SetState(pgoal, -1);
            break;
        }
    } while (pgoal->phase != phase);
}
}
