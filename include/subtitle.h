/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SUBTITLE, the on-screen subtitle record of the movie text: a stream id, a colour and a set of flags. Its functions of src/new_2271f8:
   ResetSubtitle resets it (-1, the colour of kind -1, 0), ShowSubtitle sets the id and a colour kind, CopySubtitleText looks the id up
   in the world's string table, DrawSubtitleTypewriter follows the stream named by sid, FormatSubtitleGrf spells grf out. Three readers agree on
   each field. C and C++. */
#ifndef SLY2_SUBTITLE_H
#define SLY2_SUBTITLE_H
#include "types.h"

/* A four-byte colour returned by value: ColorFromSpeaker receives its result through a hidden pointer, which a user-declared
   constructor gives it under g++ 2.95 (see ShowSubtitle). */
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
    /* 0x0 */ s32 sid;      /* the stream or string id, -1 when none: ResetSubtitle sets it, ShowSubtitle, CopySubtitleText, DrawSubtitleTypewriter read it */
    /* 0x4 */ struct Color4 color; /* ResetSubtitle and ShowSubtitle set it from ColorFromSpeaker (copied byte-aligned) */
    /* 0x8 */ u32 grf;      /* ResetSubtitle clears it; FormatSubtitleGrf tests its bits */
};

/* a flag of SUBTITLE::grf and the character it is spelt with */
struct GRFCHAR {
    u32 grf;
    u8 ch;
};

/* the sixteen of them (0x2A97F8): FormatSubtitleGrf */
struct GRFTABLE {
    struct GRFCHAR entry[16];
};
#endif
