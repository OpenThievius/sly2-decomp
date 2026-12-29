// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
void GoalAnim_Activate(GOALANIM *goal);
MATRIX4 *PmatLoWorld(LO *plo);
struct LO;
s128 PosLoWorld(LO *plo);
float atan2f(float, float);
struct GUARDHEADING;
void SetGuardHeadingRad(struct GUARDHEADING *pheading, f32 radTarget);
float RadNormalize__Ff(float);
QW ComputePolarOffset(float, float, float);
void SetJumperTarget(JUMPER *pjumper, QW pos);
struct AIMSTATE;
void SetGuardAimState(STEPGUARD *pguard, AIMSTATE *paimstate, int lookFrom, QW vecLook);
void Goal_MarkActive(GOAL *pgoal);
void ReplaceSwHitFx(SW *, int, QW, void *, HITFX **);
struct PO;
PO *PpoSwFocusBase(SW *psw);
int FSoDescendsFrom(SO *pso, SO *psoTarget);
void StartPadRecordPattern(JOY *joy, s32 rumk, f32 duration);
extern SW g_sw;
extern JOY g_joy;
extern QW g_2a2dd0;
extern void *g_2f7900;
void GoalHit_Activate(GOALHIT *pgoal) {
    GoalAnim_Activate(pgoal);
    QW squares = SquaredLength(pgoal->args.vecVelocity.q);
    int moving = 0;
    float length = LaneX(SqrtX(squares));
    if (length > 0.0001f)
        moving = pgoal->args.grfHit != 0x40000;
    float heading;
    if (moving) {
        heading = atan2f(-pgoal->args.vecVelocity.f[1], -pgoal->args.vecVelocity.f[0]);
    } else {
        MATRIX4 *pmat = PmatLoWorld(pgoal->pstep);
        heading = atan2f(pmat->mat[0][1], PmatLoWorld(pgoal->pstep)->mat[0][0]);
    }
    SetGuardHeadingRad(&((STEPGUARD *)pgoal->pstep)->heading, heading);
    if (pgoal->panimref) {
        if (pgoal->panimref->kind == 2) {
            QW cylinder = ComputePolarOffset(
                RadNormalize__Ff(pgoal->pstep->radHeading + 3.1415927f),
                ((JUMPANIM *)pgoal->panimref->pdata)->distance, 0.0f);
            QW position = PosLoWorld(pgoal->pstep);
            ANIMREF *panimref = pgoal->panimref;
            QW target = VectorAdd(position, cylinder);
            SetJumperTarget((JUMPER *)panimref->pinst, target);
        }
    }
    SetGuardAimState((STEPGUARD *)pgoal->pstep, 0, 0, g_2a2dd0);
    if (pgoal->state == 0)
        Goal_MarkActive(pgoal);
    ReplaceSwHitFx(&g_sw, 1, PosLoWorld(pgoal->pstep), (STEPGUARD *)pgoal->pstep, &((STEPGUARD *)pgoal->pstep)->phitfx);
    pgoal->tLimit = 3.4028235e38f;
    pgoal->tJolt = 3.4028235e38f;
    ((STEPGUARD *)pgoal->pstep)->tCooldown = 0;
    if (((STEPGUARD *)pgoal->pstep)->field_0x334 != 0) {
        void *focus = PpoSwFocusBase(&g_sw);
        if (focus != 0) {
            if (FSoDescendsFrom((SO *)pgoal->args.arg, (SO *)focus) != 0) {
                if (focus == g_2f7900 || (pgoal->args.grfHit & 0x40000) != 0) {
                    StartPadRecordPattern(&g_joy, 3, 0.15f);
                    pgoal->tJolt = g_2dded0.t + 0.050000004f;
                }
            }
        }
        pgoal->tLimit = g_2dded0.t + 0.13333334f;
    }
}
}
