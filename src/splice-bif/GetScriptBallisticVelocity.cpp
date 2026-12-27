// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
#include "phys.h"
#include "so.h"
#include "timedcall.h"
struct CFrame;
extern "C" {
extern "C" CRef CRef_RefCoerceF32(CRef *);
QW FCalculateMuzzleVelocity__FP6VECTORT0fT0P2SO(QW, QW, float, QW);
}

#define DEFAULT_GRAVITY -1750.0f

// Gives `value` a payload of the kind `tag` and returns its address.
static inline QW *SetTagAndGetPayload(CRef *value, TAGK tag)
{
    value->SetTag(tag);
    return (QW *)value->m_tag.m_pvector;
}

// Script built-in: the velocity that throws something from arguments[0] to arguments[1] at the launch angle arguments[2]. arguments[3] may list
// the object thrown, whose own gravity is then used.
extern "C" CRef GetScriptBallisticVelocity(int count, CRef *arguments, CFrame *frame)
{
    VECTOR gravity;
    gravity.x = 0.0f;
    gravity.z = DEFAULT_GRAVITY;
    gravity.y = 0.0f;
    if (arguments[3].m_tagk != SCRIPT_TAG_EMPTY_LIST) {
        SO *object = (SO *)arguments[3].m_tag.m_ppair->ref.m_tag.m_pbasic;
        if (object != 0 && object->pphys != 0) {
            *(QW *)&gravity = object->pphys->dvGravity;
        }
    }
    CRef result;
    QW *velocity = SetTagAndGetPayload(&result, TAGK_Vector);
    QW acceleration = *(QW *)&gravity;
    QW from = *(QW *)arguments[0].m_tag.m_pvector;
    QW to = *(QW *)arguments[1].m_tag.m_pvector;
    {
        CRef angle = CRef_RefCoerceF32(&arguments[2]);
        *velocity = FCalculateMuzzleVelocity__FP6VECTORT0fT0P2SO(from, to, angle.m_tag.m_g, acceleration);
    }
    return result;
}
