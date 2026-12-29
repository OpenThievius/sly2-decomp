// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "asega.h"
#include "stepguard.h"
#include "vu0inline.h"
#include "sma.h"
#include "diranim.h"
/* what STEPGUARD::field_0xFC4 points at: a pointer to the velocity scale */
struct GuardMotionScale { u8 unknown_0x0[0x8]; f32 *pvalue; };
extern "C" QW g_2a2dd0;
extern "C" void UpdateJumper(JUMPER *pjumper);
extern "C" QW VelLoFromAsega(float t, void *plo, ASEGA *pasega);
extern "C" QW VelAsegaChannel6(void *plo, ASEGA *pasega, float t);

extern "C" void ApplyAnimrefMotion(ANIMREF *ref, STEPGUARD *guard)
{
    VectorHolder scale;
    QW vel = g_2a2dd0;
    QW ang = vel;
    int kind = ref->kind;
    ASEGA *pasega;
    switch (kind) {
    case 0:
    case 1:
        if (kind == 0) pasega = (ASEGA *)ref->pinst;
        else pasega = ((SMA *)ref->pinst)->pasega;
        if (pasega != 0) {
            vel = VelLoFromAsega(pasega->tLocal, guard, pasega);
            ang = VelAsegaChannel6(guard, pasega, pasega->tLocal);
        }
        break;
    case 2: {
        UpdateJumper((JUMPER *)ref->pinst);
        JUMPER *jumper = (JUMPER *)ref->pinst;
        int state = jumper->state;
        if (state > 0) {
            if (state < 3) break;
            if (state == 4) break;
        }
        ASEGA *pasegaJump = jumper->pasega;
        vel = VelLoFromAsega(pasegaJump->tLocal, guard, pasegaJump);
        break;
    }
    case 3:
        vel = ((DIRANIM *)ref->pinst)->direction;
        break;
    }
    GuardMotionScale *pscale = (GuardMotionScale *)guard->field_0xFC4;
    if (pscale != 0) {
        scale = VectorHolderFromMemory(*pscale->pvalue);
        vel = VectorScaleX(vel, scale.m_q);
    }
    guard->velLock = ang;
    scale = VectorHolderFromFloat(-1.0f);
    guard->velGoal = VectorScaleX(vel, scale.m_q);
}
