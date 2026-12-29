/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SNDPLAY, the request to play a sound that func_002322F0 and func_00232320 pass to the sound library (0x30 bytes, cleared first): StartAmb
   and func_001FEED0 fill one. C and C++. */
#ifndef SLY2_SNDPLAY_H
#define SLY2_SNDPLAY_H
#include "types.h"
struct SNDPLAY {
    /* 0x00 */ s32 hBank;    /* SNDSYSTEM::bank */
    u8 unknown_0x4[0x4];
    /* 0x08 */ s32 vol;      /* StartAmb: read when grf has bit 4 */
    /* 0x0C */ s32 pan;      /* StartAmb: bit 8 */
    /* 0x10 */ s16 isndrec;  /* the sound's index in the bank: IsndbankFromPsndbank */
    u8 unknown_0x12[0xE];
    /* 0x20 */ s16 pitch;    /* StartAmb: bit 0x10 */
    u8 unknown_0x22[0x6];
    /* 0x28 */ u32 grf;
    u8 unknown_0x2C[0x4];
};
#if defined(__mips__)
typedef char check_SNDPLAY_size[(sizeof(struct SNDPLAY) == 0x30) ? 1 : -1];
#endif
#endif
