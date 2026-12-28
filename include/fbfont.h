/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The movie font of src/font-break/ (DxFromFontCh, PglyphFromFontCh; FindFontCharacter maps a character to a 1-based glyph index):
   a table of 0x40-byte glyph records at 0x14 and the advance of each glyph at 0x1C, the codes at 0x24. Not CFONT (cfont.h): its field 0x14 is the
   scale. C and C++. */
#ifndef FBFONT_H
#define FBFONT_H
#include "types.h"

typedef struct MOVIEGLYPH {
    u8 unknown_0x0[0x40];
} MOVIEGLYPH;

typedef struct MOVIEFONT {
    u8 unknown_0x0[0x14];
    /* 0x14 */ MOVIEGLYPH *aglyph;  /* PglyphFromFontCh */
    u8 unknown_0x18[4];
    /* 0x1C */ f32 *adx;            /* DxFromFontCh */
    /* 0x20 */ s32 codeCount;       /* FindFontCharacter */
    /* 0x24 */ s32 *codes;          /* the same: sorted */
} MOVIEFONT;

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
s32 FindFontCharacter(MOVIEFONT *font, u8 character);
f32 DxFromFontCh(MOVIEFONT *font, s32 ch);
}
#endif

#endif
