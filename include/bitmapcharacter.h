/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A movie's bitmaps and bitmap characters (src/font-break/, src/screen-font/). C and C++. */
#ifndef SLY2_BITMAPCHARACTER_H
#define SLY2_BITMAPCHARACTER_H
#include "types.h"

struct BLOT;
/* a bitmap of a movie: its quadword count and the GIF data */
struct MOVIEBITMAP {
    u8 unknown_0x0[0x18];
    s32 cqw;
    void *pqw;
};

/* a bitmap character of a movie: DrawMovieCharacter's kinds 6 (pbitmap) and 7 (its own data) */
struct BITMAPCHARACTER {
    /* 0x00 */ s32 idChar;
    /* 0x04 */ s32 kind;
    /* 0x08 */ struct BLOT *pblot;
    u8 unknown_0xC[0x4];
    /* 0x10 */ s32 shaderId;    /* BuildBitmapTexturePacket takes its texture from this shader's first frame */
    /* 0x14 */ struct MOVIEBITMAP *pbitmap;
    /* 0x18 */ s32 field_0x18;
    /* 0x1C */ s32 packetSize;  /* kind 6: the draw entry's call; kind 7: the quadword count */
    /* 0x20 */ void *pqw;       /* the packet BuildBitmapTexturePacket builds */
};

#if defined(__mips__)
typedef char check_BITMAPCHARACTER_size[(sizeof(struct BITMAPCHARACTER) == 0x24) ? 1 : -1];
#endif
#endif
