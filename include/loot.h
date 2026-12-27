/* SPDX-License-Identifier: GPL-3.0-or-later */
/* LOOT, a collectable the guards and Jt carry (Crfodb_SpawnLoot, GiveJtLoot, UpdatePickLoot): a subclass of SO. Its size and class
   number are not known; the fields below start at SO's size 0x150. Local to the sources that use it until a header is agreed. */
#ifndef SLY2_LOOT_H
#define SLY2_LOOT_H
#ifdef __cplusplus
#include "so.h"
#else
#include "types.h"
#endif

/* LOOT::state */
enum LOOTS {
    LOOTS_NIL = -1,      /* InitPickLoot */
    LOOTS_GONE = 0,      /* removed from the world, no definition selected */
    LOOTS_CARRIED = 1,   /* a guard carries it */
    LOOTS_TO_JT = 2,     /* an effect flies it to Jt */
    LOOTS_TO_GUARD = 3,  /* an effect flies it to the guard */
    LOOTS_HELD = 4,      /* Jt holds it */
    LOOTS_DROPPED = 5,   /* loose in the world */
    LOOTS_GIVEN = 6      /* GiveJtLoot: handed to Jt without an effect */
};

#define LOOTDEF_MAX 0x20 /* the room of the table while it is loaded */

/* one 0x2C-byte definition of the table at LOOT::alootdef: SelectLootDef reads the id, func_0013C3B8 fills the entry (its other words
   are in that function's own view: one reader) */
struct LOOTDEF {
    /* 0x0 */ s32 id;             /* SelectLootDef compares it, func_0013C3B8 sets it */
    /* 0x4 */ s32 field_0x4;       /* func_0013C3B8 sets it (its third argument): one reader, a record of LOOT's own table */
    /* 0x8 */ s32 fDropOnHit;    /* ZapTakeDamage drops the held loot on any hit while it is set (one reader) */
    /* 0xC */ s32 timed;           /* UpdatePickLoot (its own view): one reader */
    /* 0x10 */ s32 fAllowed;       /* Crfodb_OnGrab refuses the loot during a job while it is 0 */
    /* 0x14 */ s32 field_0x14;     /* func_0013C3B8 sets it (its last argument); Crfodb_OnGrab compares it with the kind the guard takes */
    /* 0x18 */ s32 field_0x18;     /* func_0013C3B8 sets -1: one reader */
    /* 0x1C */ u32 cslot;          /* func_0013C448 reads it as the count of the slots at 0x20, func_0013C3B8 clears it: two readers agree */
    /* 0x20 */ s32 aslot[3];       /* func_0013C448 appends to it, SetLootState hands each to func_001F6978 */
};

#ifdef __cplusplus
struct LOOT : SO {
    /* 0x150 */ s32 clootdef;           /* SelectLootDef (count), func_0013C3B8 (appends while below 0x20) */
    /* 0x154 */ struct LOOTDEF *alootdef; /* the same two functions */
    /* 0x158 */ struct LOOTDEF *plootdefSel; /* SelectLootDef, func_0013C440 (clears), LootId (reads its id), UpdatePickLoot, ReturnLootToGuard */
    /* 0x15C */ struct CRFODB *pguard;   /* Crfodb_SpawnLoot sets it to the guard that carries it; Crfodb_OnGrab, GiveJtLoot */
    /* 0x160 */ struct JT *pjt;      /* the player that carries it: SetLootState, GiveJtLoot, Crfodb_OnGrab; UpdatePickLoot passes it to DropJtLoot */
    /* 0x164 */ struct SO *psoClaim; /* SetLootState posts it a message when the loot leaves state 5 */
    u8 unknown_0x168[0x8];
    /* 0x170 */ QW scaleHeld;   /* InitPickLoot (from RO_002A2DE0); RenderLoot scales it from 1 to this as Jt takes it */
    /* 0x180 */ f32 dtBlend;     /* SetLootState: 0.3 when it lands in the hand, 0 when it starts there */
    /* 0x184 */ s32 state;      /* AdjustLootNewXp (tests 5); HandleLootMessage, UpdatePickLoot */
    /* 0x188 */ f32 tState;     /* UpdatePickLoot (time since state 5 began), RenderLoot (time since state 4 began) */
    union {
        /* 0x18C */ void *psender;  /* HandleLootMessage (LOOT's message handler): the sender of message 8 it acts on */
        /* 0x18C */ struct MATCH *pmatch; /* the effect that flies it (SetLootState), which ReleaseEffect ends with message 8 */
    };
};
#else
/* the C view: the three words func_0013C3B8 reads past SO's 0x150 bytes */
struct LOOT {
    u8 unknown_0x0[0x150];
    s32 clootdef;
    struct LOOTDEF *alootdef;
    struct LOOTDEF *plootdefSel;
    u8 unknown_0x15C[0x28];
    /* 0x184 */ s32 state;   /* FAbsorbLootWkr */
};
#endif
#endif
