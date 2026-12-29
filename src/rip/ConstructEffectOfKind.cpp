// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ripkinds.h"
#include "hitmark.h"

/* RIP with its virtual table pointer as a member, to set it */
struct RIPVIEW {
    int kind;
    u8 unknown_0x4[0xE8];
    void **vtable;
};

extern void *g_vtableEffect[20]; /* message */
extern void *g_vtableTumblingEffect[20]; /* tumbling */
extern void *g_vtableRisingEffect[20]; /* rising */
extern void *g_vtableFallingEffect[20]; /* falling */
extern void *g_vtableCameraSpaceEffect[20]; /* camera space */
extern void *g_vtableFacingEffect[20]; /* facing */
extern void *g_vtableDelayedEffect[20]; /* delayed */
extern void *g_vtableSpinningEffect[20]; /* spinning */
extern void *g_vtableHitMarkEffect[20]; /* hit mark */
extern void *g_vtableProjectileEffect[20]; /* projectile */
extern void *D_002D7788[20]; /* impact */

/* Makes a cleared effect of a kind in a slot: each kind has its own size and virtual table. */
extern "C" RIP *ConstructEffectOfKind(void *slot, int kind)
{
    RIPVIEW *effect;

    switch (kind) {
    case RIPKIND_PROJECTILE:
        memset(slot, 0, sizeof(FLYING));
        ((RIPVIEW *)slot)->vtable = g_vtableProjectileEffect;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_HIT_MARK:
        memset(slot, 0, sizeof(STUCK));
        ((RIPVIEW *)slot)->vtable = g_vtableHitMarkEffect;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_SPINNING:
        memset(slot, 0, sizeof(SHRAPNEL));
        ((RIPVIEW *)slot)->vtable = g_vtableSpinningEffect;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_DELAYED:
        memset(slot, 0, sizeof(MATCH));
        ((RIPVIEW *)slot)->vtable = g_vtableDelayedEffect;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_FACING:
        memset(slot, 0, sizeof(GLINT));
        ((RIPVIEW *)slot)->vtable = g_vtableFacingEffect;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_CAMERA_SPACE:
        memset(slot, 0, sizeof(SMACK));
        ((RIPVIEW *)slot)->vtable = g_vtableCameraSpaceEffect;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_TUMBLING:
        memset(slot, 0, sizeof(LEAF));
        ((RIPVIEW *)slot)->vtable = g_vtableTumblingEffect;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_FALLING:
        memset(slot, 0, sizeof(DROPLET));
        ((RIPVIEW *)slot)->vtable = g_vtableFallingEffect;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_RISING:
        memset(slot, 0, sizeof(RIP));
        ((RIPVIEW *)slot)->vtable = g_vtableRisingEffect;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_IMPACT:
        memset(slot, 0, sizeof(RIP));
        ((RIPVIEW *)slot)->vtable = D_002D7788;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_MESSAGE:
        memset(slot, 0, sizeof(REMIT));
        ((RIPVIEW *)slot)->vtable = g_vtableEffect;
        effect = (RIPVIEW *)slot;
        break;
    }
    effect->kind = kind;
    return (RIP *)effect;
}
