/* SPDX-License-Identifier: GPL-3.0-or-later */
/* JTZAP, the zap part InitJt starts in place at JT + 0xDF0 (JT::PvZap, include/jt.h), 0x110 bytes: the binoculars start at 0xF00.
   Here so that jt.h can hold it as a member on a host, where JT's own layout no longer puts the part at retail's offset; jtzap.h
   (which includes this) adds ZAPXP and the layout checks. Both builds declare the whole part; the PS2 build's JT keeps its own words
   for 0xDF0 to 0xF00 (jt.h) and nothing takes sizeof(JTZAP) or an array of it. C++ only. */
#ifndef SLY2_JTZAPPART_H
#define SLY2_JTZAPPART_H
#include "types.h"
#include "bytes8.h"
#include "sly2.h"
#ifdef __mips__
#include "jt.h"
#include "so.h"
#else
/* jt.h includes this header on a host, before JT */
#include "pmf.h"
struct JT;
struct SO;
#endif

/* One of the 7 points PostJtLoadZap copies from g_azappointDefault (0x54 bytes): an oid it looks up as a kind 6 object of the player, the
   object it finds (PxfFindSo, which other users store as an XF) and a float (30.0 or 60.0 in the table; reader unknown) */
struct ZAPPOINT {
    /* 0x0 */ s32 oid;
    /* 0x4 */ f32 field_0x4;
    /* 0x8 */ struct XF *pxf;
};

/* The record of one hit, which SO::FAbsorbWkr (slot 75), STEP::FLethalHit (slot 86) and ZapTakeDamage take */
struct ZPD {
    /* 0x00 */ SO *ptarget;      /* ZapTakeDamage: what dealt the hit (a guard in mode 8 or 0xD halves it) */
    u8 unknown_0x4[0x8];
    /* 0x0C */ s32 grftak;       /* the kind of hit: JT_FLethalHit, ZapTakeDamage */
    /* 0x10 */ s32 dhealth;      /* the change of health: JT_FLethalHit; ZapTakeDamage stores the curve's value */
    u8 unknown_0x14[0x1C];
    /* 0x30 */ VECTOR vecKnock;  /* the knockback velocity: ZapKnockback */
    u8 unknown_0x40[0x4];
    /* 0x44 */ u32 grf;          /* FAbsorbDprizeWkr */
    u8 unknown_0x48[0x18];
};

struct JTZAP {
    /* 0x00 */ JT *pjt;          /* ZapFinishReaction, ZapFinishFallRecovery: SetJmpState gets pjt->PvJmp(); WarpZapToSafePoint passes it on */
    /* 0x04 */ s32 state;        /* AdjustJtZapNewXp (switch), func_001A2160 (switch), func_001A23C0 (-1 test) */
    /* 0x08 */ f32 tState;       /* UpdateZapPost: time of the last state change (state 7 waits 0.25 s, FJtStuck takes it); certain, zap part's own function */
    /* 0x0C */ s32 field_0xC;   /* InitJtZap sets 0x28 (the zap part's own initialiser) */
    /* 0x10 */ s32 *phealth;     /* ZapFinishReaction, ZapFinishFallRecovery test it > 0; func_001A23C0 tests it <= 0 (guess: reader is the zap part, certain) */
    /* 0x14 */ s32 cpoint;       /* PostJtLoadZap: sets 7, the loop bound over apoint (its only reader in retail) */
    /* 0x18 */ ZAPPOINT *apoint; /* PostJtLoadZap: PvAllocSwCopyImpl's copy of g_azappointDefault (0x54 bytes, 7 * 12), each pxf filled in */
#ifdef __mips__
    /* 0x1C */ BYTES8 continuation;  /* SetZapContinuation stores the 8 bytes (an unaligned member-function pointer), ZapContinue takes and clears it; certain */
#else
    const PMF *pcontinuation;     /* on a host a PMF is 16 bytes: the slot holds the address of the constant instead (they are all static data) */
#endif
    u8 unknown_0x24[0xC];
    union {
        /* 0x30 */ struct ZPD zpd;   /* ZapTakeDamage copies the hit's record here whole */
        struct {
            /* 0x30 */ SO *ptarget;      /* ZapFinishReaction, ZapFinishFallRecovery: tests its grfso bit 33 */
            u8 unknown_0x34[0x8];
            /* 0x3C */ s32 grftak;       /* ZapKnockback switches on it: the kind of hit */
            u8 unknown_0x40[0x20];
            /* 0x60 */ QW vecKnock;      /* ZapKnockback: the knockback velocity */
            u8 unknown_0x70[0x20];
        };
    };
    /* 0x90 */ s32 flash;        /* func_001A23C0 compares it with 1; UpdateZapPost tests it against -1 (no flash) */
    /* 0x94 */ f32 tPulseStart;  /* UpdateZapPost: the pulse's phase starts here */
    /* 0x98 */ f32 tFlash;       /* UpdateZapPost: start of the fade-out; SetJtZapState sets it on entering state -1, 3.4e38 on leaving */
    /* 0x9C */ f32 dtFlash;      /* UpdateZapPost: its length */
    /* The rest of the part, to 0x110 (on the PS2 build jt.h's JT declares 0xE90 to 0xF00 itself) */
    /* 0xA0 */ void *aaseg[13];      /* SetJtZapState applies aaseg[state] (aaseg[0] or aaseg[8] when it is empty), one per state 0 to 12; the
                                        next array starts at 0xD4 */
    /* 0xD4 */ void *aasegBase[13];  /* bevy_player_p7_damage_1a23f8: the first one set from aasegBase[state] along D_002BFB28's fallback
                                        chain (BindJtStepAseg, SetMurrayAnimBase and func_00135D80 take it as the base animation) */
    /* 0x108 */ void *pasegHit;      /* ZapTakeDamage applies it to pasegaHandle when the hit leaves the player standing */
    /* 0x10C */ void *pasegaHandle;  /* JT::pasegaHandle (JT + 0xEFC): ZapTakeDamage passes its address to ApplyAsegToHandle, UpdateJt
                                        releases it once gone */
};

#endif
