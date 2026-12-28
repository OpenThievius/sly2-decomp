// SPDX-License-Identifier: GPL-3.0-or-later
// UpdateDysh: while the dish rides a guard (state 5) it turns the guard with the object it follows and scales him on a curve of the
// time held; when that time is up it pays the prizes, removes the guard and lets go.
#include "sly2.h"
#include "clq.h"
#include "clock.h"
#include "dysh.h"
#include "goals.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "stepguard.h"
#include "sw.h"
#include "vu0inline.h"

extern "C" {
extern SW g_sw;
struct CAMERAFOLLOW;
extern CAMERAFOLLOW g_jobmgr;
extern LM g_2bbb60;
void UpdateGadgetObj(GADGETOBJ *);
GOALB0 *FindStepGoal(STEPGUARD *, int);
s32 FGoalStunDone(struct GOALB0 *pgoal);
void GoalStun_SetState(GOALB0 *, int);
MATRIX3Q *PmatLoWorld(LO *);
struct LO;
s128 PosLoWorld(LO *plo);
struct GUARDHEADING;
void SetGuardHeadingMat(struct GUARDHEADING *pheading, struct MATRIX3Q *pmat);
struct LOOKATGOAL;
void SetAct1Target(LOOKATGOAL *plookat, QW pos);
struct SO;
void CpdprizeAttractSwDprizes(SW *psw, int cid, QW pos, SO *psoSource, int cprize);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
}
extern float D_FLT_002C43B0;
extern CLQ D_FLT_002C43C0;

static inline float GEvaluateClq(CLQ *pclq, float u)
{
    return pclq->g0 + u * (pclq->g1 + u * pclq->g2);
}

static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

extern "C" void UpdateDysh(DYSH *pdysh)
{
    UpdateGadgetObj(pdysh);
    int state;
    do {
        state = pdysh->state;
        if (state == 5) {
            if (pdysh->pguard == 0) {
                pdysh->SetState(3);
            } else {
                GOALB0 *pgoal = FindStepGoal(pdysh->pguard, GOALCID_B0);
                if (pgoal == 0 || FGoalStunDone(pgoal)) {
                    pdysh->SetState(2);
                } else {
                    MATRIX3Q mat = *(pdysh->ploPos ? PmatLoWorld(pdysh->ploPos) : PmatLoWorld(pdysh));
                    SetGuardHeadingMat(&pdysh->pguard->heading, &mat);
                    if (pgoal->state != 4) {
                        QW pos = pdysh->ploPos ? PosLoWorld(pdysh->ploPos) : PosLoWorld(pdysh);
                        QW posGuard = PosLoWorld(pdysh->pguard);
                        if (LaneX(SqrtX(SquaredLength(VectorSub(pos, posGuard)))) < 100.0f)
                            GoalStun_SetState(pgoal, 4);
                    }
                    if (pdysh->pguard->field_0xFC4 != 0) {
                        float scale = GLimitLm(&g_2bbb60, GEvaluateClq(&D_FLT_002C43C0, (g_2dded0.t - pdysh->field_0x154) / D_FLT_002C43B0));
                        SetAct1Target((LOOKATGOAL *)pdysh->pguard->field_0xFC4, SplatLowWord(QuadFromFloat(scale)));
                    }
                    if (D_FLT_002C43B0 < g_2dded0.t - pdysh->field_0x154) {
                        CpdprizeAttractSwDprizes(&g_sw, 0x5D, PosLoWorld(pdysh->ploPos), pdysh, 1);
                        pdysh->pguard->Remove();
                        bevy_camera_follow_activity(&g_jobmgr, 0x18, pdysh->pguard);
                        pdysh->SetState(3);
                    }
                }
            }
        }
    } while (pdysh->state != state);
}
