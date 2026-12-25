// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"

/* The effect kinds, named after what the functions of each kind's table do (src/data/rip_1cde70_2d7468.cpp). */
enum RIPKIND {
    RIPKIND_RISING = 0,       /* wanders upwards, and ends when it leaves its target (BUBLET) */
    RIPKIND_FALLING = 1,      /* falls, and leaves an impact when it enters its target (DROPLET) */
    RIPKIND_MESSAGE = 2,      /* explodes an object at a rate (REMIT) */
    RIPKIND_PROJECTILE = 3,   /* faces along its velocity and leaves a hit mark (FLYING) */
    RIPKIND_FACING = 4,       /* follows an object and faces the camera (GLINT) */
    RIPKIND_TUMBLING = 5,     /* flips as it falls and leaves a hit mark (LEAF) */
    RIPKIND_DELAYED = 6,      /* carries an object from its pose to another's (MATCH) */
    RIPKIND_IMPACT = 7,       /* only the shared functions: what a falling effect leaves */
    RIPKIND_SPINNING = 8,     /* bounces with its own radius, restitution and friction (SHRAPNEL) */
    RIPKIND_CAMERA_SPACE = 9, /* flies to a point of the screen (SMACK) */
    RIPKIND_HIT_MARK = 10     /* held on the object that was hit (STUCK) */
};

/* the two words set here; rip.h has the whole record */
struct RIP {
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
    RIP *effect;

    switch (kind) {
    case RIPKIND_PROJECTILE:
        memset(slot, 0, 0x100);
        ((RIP *)slot)->vtable = D_002D7738;
        effect = (RIP *)slot;
        break;
    case RIPKIND_HIT_MARK:
        memset(slot, 0, 0x100);
        ((RIP *)slot)->vtable = D_002D76E8;
        effect = (RIP *)slot;
        break;
    case RIPKIND_SPINNING:
        memset(slot, 0, 0x100);
        ((RIP *)slot)->vtable = D_002D7698;
        effect = (RIP *)slot;
        break;
    case RIPKIND_DELAYED:
        memset(slot, 0, 0x110);
        ((RIP *)slot)->vtable = D_002D7648;
        effect = (RIP *)slot;
        break;
    case RIPKIND_FACING:
        memset(slot, 0, 0x100);
        ((RIP *)slot)->vtable = D_002D75F8;
        effect = (RIP *)slot;
        break;
    case RIPKIND_CAMERA_SPACE:
        memset(slot, 0, 0x110);
        ((RIP *)slot)->vtable = D_002D75A8;
        effect = (RIP *)slot;
        break;
    case RIPKIND_TUMBLING:
        memset(slot, 0, 0xF0);
        ((RIP *)slot)->vtable = D_002D74B8;
        effect = (RIP *)slot;
        break;
    case RIPKIND_FALLING:
        memset(slot, 0, 0x100);
        ((RIP *)slot)->vtable = D_002D7558;
        effect = (RIP *)slot;
        break;
    case RIPKIND_RISING:
        memset(slot, 0, 0xF0);
        ((RIP *)slot)->vtable = D_002D7508;
        effect = (RIP *)slot;
        break;
    case RIPKIND_IMPACT:
        memset(slot, 0, 0xF0);
        ((RIP *)slot)->vtable = D_002D7788;
        effect = (RIP *)slot;
        break;
    case RIPKIND_MESSAGE:
        memset(slot, 0, 0x100);
        ((RIP *)slot)->vtable = D_002D7468;
        effect = (RIP *)slot;
        break;
    }
    effect->kind = kind;
    return effect;
}
