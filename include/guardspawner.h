/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GUARDSPAWNER, the object that keeps guards spawned around the player: an LO subclass (its Update is UpdateGuardSpawner, which starts
   with UpdateLo), class not recovered. It holds the spawn points the level lists (GUARDSPAWNPOINT, 0x1C bytes each), the slots of
   the guards it keeps alive (GUARDSPAWNSLOT, 0x30 each) and the delays it waits. C++ only. The class is certain (its methods read
   the fields below), so one reader is enough here, as in lo.h; each field names its readers. */
#ifndef SLY2_GUARDSPAWNER_H
#define SLY2_GUARDSPAWNER_H
#include "types.h"
#include "lo.h"

struct STEPGUARD;
struct ALERT;

/* one spawn point, 0x1C bytes: PostGuardSpawnerLoad fills the object ids in (PostLoad), UpdateGuardSpawner and ReleaseGuardSpawnSlot mark it busy */
struct GUARDSPAWNPOINT {
    /* 0x0 */ s32 kind;            /* PostGuardSpawnerLoad: 1 also leases a script object, 0 and 2 only find the object */
    /* 0x4 */ s32 oid;             /* PostGuardSpawnerLoad */
    /* 0x8 */ struct LO *plo;      /* PostGuardSpawnerLoad: PloFindSwObject of oid */
    /* 0xC */ void *ploAux;        /* PostGuardSpawnerLoad: the script object it makes for kind 1 */
    /* 0x10 */ void *auxData;      /* PostGuardSpawnerLoad: that object's data pointer (at its 0x54) */
    /* 0x14 */ s32 fBusy;          /* UpdateGuardSpawner sets it with a guard, ReleaseGuardSpawnSlot clears it */
    /* 0x18 */ f32 tReady;         /* ReleaseGuardSpawnSlot: the time the point may be used again */
};

/* one slot of a guard, 0x30 bytes: PslotChooseSpawn picks one, UpdateGuardSpawner fills it, ReleaseGuardSpawnSlot releases it */
struct GUARDSPAWNSLOT {
    /* 0x0 */ struct STEPGUARD *pactor; /* UpdateGuardSpawner, ReleaseGuardSpawnSlot, PslotChooseSpawn (as a void pointer), RemoveGuardSpawner */
    /* 0x4 */ f32 tSpawn;          /* UpdateGuardSpawner, PslotChooseSpawn */
    /* 0x8 */ f32 tFree;           /* ReleaseGuardSpawnSlot, PslotChooseSpawn */
    /* 0xC */ struct GUARDSPAWNPOINT *ppoint; /* UpdateGuardSpawner, ReleaseGuardSpawnSlot */
    /* 0x10 */ s32 kind;           /* ReleaseGuardSpawnSlot */
    u8 unknown_0x14[0xC];
    /* 0x20 */ QW posRelease;      /* ReleaseGuardSpawnSlot */
};

struct GUARDSPAWNER : LO {
    /* 0x50 */ s32 count;          /* the spawn points: PostGuardSpawnerLoad, LoadGuardSpawnerFromBrx */
    /* 0x54 */ struct GUARDSPAWNPOINT *points; /* PostGuardSpawnerLoad, LoadGuardSpawnerFromBrx */
    /* 0x58 */ s32 cSlot;          /* slots in use: ReleaseGuardSpawnSlot, UpdateGuardSpawner */
    /* 0x5C */ s32 cSlotMax;       /* the slots: PostGuardSpawnerLoad, UpdateGuardSpawner, RemoveGuardSpawner, PslotChooseSpawn */
    /* 0x60 */ struct GUARDSPAWNSLOT *slots; /* PostGuardSpawnerLoad, RemoveGuardSpawner, PslotChooseSpawn */
    u8 unknown_0x64[0xC];
    /* 0x70 */ QW posLast;         /* UpdateGuardSpawner: where the player was at the last spawn */
    /* 0x80 */ f32 sRadiusXy;      /* NCheckSpawnPosition: the farthest a point may be in xy (when fCheckRadius); InitGuardSpawner (Init) sets 5500.0 */
    /* 0x84 */ s32 fCheckInner;    /* NCheckSpawnPosition: also test the inner screen box. Init sets 1 here and in the next two */
    /* 0x88 */ s32 fCheckRadius;   /* NCheckSpawnPosition: test sRadiusXy */
    /* 0x8C */ s32 fCheckLine;     /* NCheckSpawnPosition: test the line from the camera */
    /* 0x90 */ s32 clo;            /* the guard templates it clones: PactorSpawnAt */
    /* 0x94 */ struct LO **aplo;   /* their array: PactorSpawnAt reads it, LoadGuardSpawnerFromBrx stores it */
    /* 0x98 */ s32 offsetCount;    /* AddSpawnerOffset, LoadGuardSpawnerFromBrx */
    /* 0x9C */ QW *offsets;        /* AddSpawnerOffset */
    /* 0xA0 */ f32 dtFree;         /* ReleaseGuardSpawnSlot: how long a released slot waits (kind 1) */
    /* 0xA4 */ f32 dtReady;        /* ReleaseGuardSpawnSlot: how long its spawn point waits (kind 1) */
    /* 0xA8 */ f32 tNext;          /* UpdateGuardSpawner: when it spawns next */
    /* 0xAC */ s32 mode;           /* UpdateGuardSpawner: 0 never, 1 within a time of an alert, 2 and 3 always */
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(GUARDSPAWNER, count, 0x50);
SLY2_OFFSET_CHECK(GUARDSPAWNER, cSlot, 0x58);
SLY2_OFFSET_CHECK(GUARDSPAWNER, slots, 0x60);
SLY2_OFFSET_CHECK(GUARDSPAWNER, posLast, 0x70);
SLY2_OFFSET_CHECK(GUARDSPAWNER, offsetCount, 0x98);
SLY2_OFFSET_CHECK(GUARDSPAWNER, dtFree, 0xA0);
SLY2_OFFSET_CHECK(GUARDSPAWNER, mode, 0xAC);
SLY2_SIZE_CHECK(GUARDSPAWNPOINT, 0x1C);
SLY2_SIZE_CHECK(GUARDSPAWNSLOT, 0x30);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void ReleaseGuardSpawnSlot(GUARDSPAWNER *pspawner, GUARDSPAWNSLOT *pslot, int kind, unsigned fKeepPoint);
}
#endif

#endif
