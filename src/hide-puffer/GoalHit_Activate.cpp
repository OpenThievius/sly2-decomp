// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
void func_00174950(GOALANIM *goal);
MATRIX4 *PmatLoWorld(LO *plo);
struct LO;
s128 PosLoWorld(LO *plo);
float atan2f(float, float);
struct GUARDHEADING;
void func_00209818(struct GUARDHEADING *pheading, f32 radTarget);
float RadNormalize__Ff(float);
QW ComputePolarOffset(float, float, float);
void SetJumperTarget(JUMPER *pjumper, QW pos);
struct AIMSTATE;
void func_0020AB68(STEPGUARD *pguard, AIMSTATE *paimstate, int lookFrom, QW vecLook);
void func_001EEFC0(GOAL *pgoal);
void ReplaceSwHitFx(SW *pworld, int, QW, STEPGUARD *pguard, void *pfx);
struct PO;
PO *PpoSwFocusBase(SW *psw);
int func_001A6AF8(SO *pso, SO *psoTarget);
void StartPadRecordPattern(JOY *joy, s32 rumk, f32 duration);
extern SW B_003DD490;
extern JOY B_002DFC00;
extern QW g_2a2dd0;
extern void *g_2f7900;
void GoalHit_Activate(GOALHIT *pgoal) {
    func_00174950(pgoal);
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
    func_00209818(&((STEPGUARD *)pgoal->pstep)->heading, heading);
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
    func_0020AB68((STEPGUARD *)pgoal->pstep, 0, 0, g_2a2dd0);
    if (pgoal->state == 0)
        func_001EEFC0(pgoal);
    ReplaceSwHitFx(&B_003DD490, 1, PosLoWorld(pgoal->pstep), (STEPGUARD *)pgoal->pstep, &((STEPGUARD *)pgoal->pstep)->phitfx);
    pgoal->tLimit = 3.4028235e38f;
    pgoal->tJolt = 3.4028235e38f;
    ((STEPGUARD *)pgoal->pstep)->tCooldown = 0;
    if (((STEPGUARD *)pgoal->pstep)->field_0x334 != 0) {
        void *focus = PpoSwFocusBase(&B_003DD490);
        if (focus != 0) {
            if (func_001A6AF8((SO *)pgoal->args.arg, (SO *)focus) != 0) {
                if (focus == g_2f7900 || (pgoal->args.grfHit & 0x40000) != 0) {
                    StartPadRecordPattern(&B_002DFC00, 3, 0.15f);
                    pgoal->tJolt = g_2dded0.t + 0.050000004f;
                }
            }
        }
        pgoal->tLimit = g_2dded0.t + 0.13333334f;
    }
}
}
