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

extern void *D_002D7468[20]; /* message */
extern void *D_002D74B8[20]; /* tumbling */
extern void *D_002D7508[20]; /* rising */
extern void *D_002D7558[20]; /* falling */
extern void *D_002D75A8[20]; /* camera space */
extern void *D_002D75F8[20]; /* facing */
extern void *D_002D7648[20]; /* delayed */
extern void *D_002D7698[20]; /* spinning */
extern void *D_002D76E8[20]; /* hit mark */
extern void *D_002D7738[20]; /* projectile */
extern void *D_002D7788[20]; /* impact */

/* Makes a cleared effect of a kind in a slot: each kind has its own size and virtual table. */
extern "C" RIP *ConstructEffectOfKind(void *slot, int kind)
{
    RIPVIEW *effect;

    switch (kind) {
    case RIPKIND_PROJECTILE:
        memset(slot, 0, sizeof(FLYING));
        ((RIPVIEW *)slot)->vtable = D_002D7738;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_HIT_MARK:
        memset(slot, 0, sizeof(STUCK));
        ((RIPVIEW *)slot)->vtable = D_002D76E8;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_SPINNING:
        memset(slot, 0, sizeof(SHRAPNEL));
        ((RIPVIEW *)slot)->vtable = D_002D7698;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_DELAYED:
        memset(slot, 0, sizeof(MATCH));
        ((RIPVIEW *)slot)->vtable = D_002D7648;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_FACING:
        memset(slot, 0, sizeof(GLINT));
        ((RIPVIEW *)slot)->vtable = D_002D75F8;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_CAMERA_SPACE:
        memset(slot, 0, sizeof(SMACK));
        ((RIPVIEW *)slot)->vtable = D_002D75A8;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_TUMBLING:
        memset(slot, 0, sizeof(LEAF));
        ((RIPVIEW *)slot)->vtable = D_002D74B8;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_FALLING:
        memset(slot, 0, sizeof(DROPLET));
        ((RIPVIEW *)slot)->vtable = D_002D7558;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_RISING:
        memset(slot, 0, sizeof(RIP));
        ((RIPVIEW *)slot)->vtable = D_002D7508;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_IMPACT:
        memset(slot, 0, sizeof(RIP));
        ((RIPVIEW *)slot)->vtable = D_002D7788;
        effect = (RIPVIEW *)slot;
        break;
    case RIPKIND_MESSAGE:
        memset(slot, 0, sizeof(REMIT));
        ((RIPVIEW *)slot)->vtable = D_002D7468;
        effect = (RIPVIEW *)slot;
        break;
    }
    effect->kind = kind;
    return (RIP *)effect;
}
