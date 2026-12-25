// SPDX-License-Identifier: GPL-3.0-or-later
#include "rip.h"
extern "C" {
void func_001CE9B8(RIP *effect, EMITB *record);

/* a FLYING RIP keeps what its emitter gave it after the RIP */
struct FLYING : RIP {
    /* 0xF0 */ s32 hitMarkObject; /* the object its hit mark shows (FBounceFlying) */
    /* 0xF4 */ s32 facesCamera;   /* drawn with its up towards the camera (RenderFlying) */
};

/* Hands a projectile effect the words of the spawn record that made it. */
void CopyEffectSourceIds(FLYING *effect, EMITB *record) {
    func_001CE9B8(effect, record);
    effect->hitMarkObject = record->pinfo->field_0xC;
    effect->facesCamera = record->params.payload;
}

}
