/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SUBTITLE, the on-screen subtitle record of the movie text: a stream id, a colour and a set of flags. Its functions of src/new_2271f8:
   ResetSubtitle resets it (-1, the colour of kind -1, 0), func_00227728 sets the id and a colour kind, func_002277D0 looks the id up
   in the world's string table, func_00227820 follows the stream named by sid, func_00227940 spells grf out. Three readers agree on
   each field. C and C++. */
#ifndef SLY2_SUBTITLE_H
#define SLY2_SUBTITLE_H
#include "types.h"

/* A four-byte colour returned by value: func_002275B8 receives its result through a hidden pointer, which a user-declared
   constructor gives it under g++ 2.95 (see func_00227728). */
struct Color4 {
    u8 channel[4];
#ifdef __cplusplus
    Color4() {}
    Color4(u8 red, u8 green, u8 blue, u8 alpha)
    {
        channel[0] = red; channel[1] = green; channel[2] = blue; channel[3] = alpha;
    }
#endif
};

struct SUBTITLE {
    /* 0x0 */ s32 sid;      /* the stream or string id, -1 when none: ResetSubtitle sets it, func_00227728, func_002277D0, func_00227820 read it */
    /* 0x4 */ struct Color4 color; /* ResetSubtitle and func_00227728 set it from func_002275B8 (copied byte-aligned) */
    /* 0x8 */ u32 grf;      /* ResetSubtitle clears it; func_00227940 tests its bits */
};

/* a flag of SUBTITLE::grf and the character it is spelt with */
struct GRFCHAR {
    u32 grf;
    u8 ch;
};

/* the sixteen of them (0x2A97F8): func_00227940 */
struct GRFTABLE {
    struct GRFCHAR entry[16];
};
#endif
