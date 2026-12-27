// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly.h"
#include "stepguard.h"
#include "goals.h"
#include "joy.h"
#define PI 3.14159274f

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
int FCheckLm__FP2LMf(LM *, float);
struct GOALSTACK;
GOAL *GoalStack_PgoalFind(GOALSTACK *stack, int cid);
void SetJtState(SLY *, int, int);
float atan2f(float, float);
float RadNormalize__Ff(float);
extern float D_002BF4AC; /* how near the guard holding him must be, in xy */
extern LM D_002BF4B0;    /* and how far above */
}
/* the swing to start, or -1 when the guard that holds him is near and he goes to state 0x10 instead */
extern "C" int ChooseJtCaneSwing(SLY *psly)
{
    STEPGUARD *pguard = (STEPGUARD *)psly->field_0x10DC;
    if (pguard != 0) {
        QW position = PosLoWorld(pguard);
        QW difference = VectorSub(position, PosLoWorld(psly));
        int fNear = 0;
        if (LaneX(SqrtX(SquaredLengthXy(difference))) < D_002BF4AC)
            fNear = FCheckLm__FP2LMf(&D_002BF4B0, LaneZInGeneralRegister(difference)) != 0;
        if (fNear) {
            GOALGRAB *pgoal = (GOALGRAB *)GoalStack_PgoalFind(((STEPGUARD *)psly->field_0x10DC)->pgoalstack(), GOALCID_Grab);
            if (pgoal != 0 && pgoal->psoHeld == psly) {
                int phase = pgoal->phase;
                if (phase < 2) {
                    if (phase >= 0) {
                        SetJtState(psly, 0x10, -1);
                        return -1;
                    }
                }
            }
        }
    }
    int swing;
    if (psly->field_0x18D0 == 5) {
        MATRIX4 *pmat = psly->PmatWorld();
        float forwardX = psly->PmatWorld()->mat[0][0];
        float dradStick = RadNormalize__Ff(psly->pjoy->radStick - atan2f(pmat->mat[0][1], forwardX));
        float magnitude = dradStick < 0.0f ? -dradStick : dradStick;
        if (magnitude < PI / 4)
            swing = 0xE;
        else if (magnitude > 3 * PI / 4)
            swing = 0x10;
        else if (dradStick > 0.0f)
            swing = 0x12;
        else
            swing = 0x14;
    } else {
        swing = psly->jts == 0 ? 0xC : 0xE;
    }
    switch (psly->jtcs) {
    case 0xC: case 0xE: case 0x10: case 0x12: case 0x14:
        swing += 1;
        break;
    case 0xD: case 0xF: case 0x11: case 0x13: case 0x15:
        break;
    default:
        if (FCheckJtCaneSide(psly) != 0)
            swing += 1;
        break;
    }
    return swing;
}
