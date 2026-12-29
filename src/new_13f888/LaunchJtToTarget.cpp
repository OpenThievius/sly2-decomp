// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "phys.h"

struct JMP;
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
QW FCalculateMuzzleVelocity__FP6VECTORT0fT0P2SO(QW, QW, float, QW);
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
}

extern "C" void LaunchJtToTarget(float gravity, float gain, JT *pjt, QW target)
{
    struct { QW posFrom; QW velocity; } local;
    local.posFrom = PosLoWorld(pjt);
    ((float *)&local.posFrom)[2] += pjt->vecLocal.z;
    local.velocity = FCalculateMuzzleVelocity__FP6VECTORT0fT0P2SO(local.posFrom, target, gravity, pjt->pphys->dvGravity);
    pjt->Slot35(local.velocity);
    if (pjt->zapState == -1) {
        SetJmpState((JMP *)pjt->PvJmp(), 8, 0, 0);
        pjt->field_0x300 = 3;
        pjt->velocityJump = local.velocity;
        ((float *)&pjt->velocityJump)[2] = 0.0f;
        pjt->gainJmp = gain;
        if (gain == 0.0f) {
            pjt->field_0x2E8 = 0;
            pjt->jmpPending = 0;
        }
    }
}
