// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "asega.h"
#include "stepguard.h"
#include "vu0inline.h"
/* what STEPGUARD::field_0xFC4 points at, as this function reads it: a pointer to the scale factor at +8 */
struct GuardMotionScale { u8 unknown_0x0[0x8]; f32 *pvalue; };
/* the instance of a kind-1 ANIMREF: the ASEGA it plays at +0x30 */
struct AnimrefObjectInstance { u8 unknown_0x0[0x30]; ASEGA *pasega; };
/* the instance of a kind-3 ANIMREF: a fixed velocity at +0x10 */
struct AnimrefDirectionInstance { u8 unknown_0x0[0x10]; QW vel; };
extern "C" QW g_2a2dd0;
void UpdateJumper(JUMPER *pjumper);
extern "C" QW func_00204E38(void *plo, ASEGA *pasega, float t);
extern "C" QW func_00204ED8(void *plo, ASEGA *pasega, float t);

void func_00209618(ANIMREF *ref, STEPGUARD *guard)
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
        else pasega = ((AnimrefObjectInstance *)ref->pinst)->pasega;
        if (pasega != 0) {
            vel = func_00204E38(guard, pasega, pasega->tLocal);
            ang = func_00204ED8(guard, pasega, pasega->tLocal);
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
        ASEGA *pasegaJump = (ASEGA *)jumper->pasega;
        vel = func_00204E38(guard, pasegaJump, pasegaJump->tLocal);
        break;
    }
    case 3:
        vel = ((AnimrefDirectionInstance *)ref->pinst)->vel;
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
