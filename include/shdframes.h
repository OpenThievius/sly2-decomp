/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SHDFRAMES, the 0x1C-byte record InitShdframes builds for each shader with flag 0x40 (LoadShadersFromBrx allocates it, calls
   InitShdframes and appends it to the list at g_sw_slShdframes; PshdframesFromOid walks that list by oid). C++ only. */
#ifndef SLY2_SHDFRAMES_H
#define SLY2_SHDFRAMES_H
#include "types.h"
#include "rgba.h"

struct SHDFRAMES {
    /* 0x00 */ s32 oid;                 /* InitShdframes copies SHD::oid; PshdframesFromOid matches it */
    /* 0x04 */ s32 field_0x6;           /* InitShdframes copies SHD::field_0x6 */
    /* 0x08 */ s32 grf;                 /* InitShdframes copies SHD::grf */
    union {
        /* 0x0C */ RGBA rgba8;          /* InitShdframes copies SHD::rgba8 */
        /* 0x0C */ u8 achannel[4];      /* the same by index: BuildParticleTextureFrames */
    };
    /* 0x10 */ s32 cframe;              /* InitShdframes: the first texture's cbmp */
    /* 0x14 */ s64 *aframe;             /* InitShdframes allocates cframe entries and fills them with GsTex0OfTex's results */
    /* 0x18 */ struct SHDFRAMES *next;  /* the list link (AppendSlEntry, ibSle 0x18); PshdframesFromOid follows it */
};

#if defined(__mips__)
typedef char check_SHDFRAMES_size[(sizeof(struct SHDFRAMES) == 0x1C) ? 1 : -1];
#endif
#endif
