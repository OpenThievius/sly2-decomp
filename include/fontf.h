/* SPDX-License-Identifier: GPL-3.0-or-later */
/* FONTF, the constant record of a built-in bitmap font, and FONTD, the descriptor that ties it to its glyph table, bitmap and palette.
   LoadBuiltInFont (src/font/fun_0015f710.cpp, the font loader InitFonts calls through the FONTD table at 0x2BE320) copies FONTF's fields
   into the CFONT (include/cfont.h) and FONTD's glyph table into CFONT::aglyff, which PglyffFromCh searches. C and C++. */
#ifndef SLY2_FONTF_H
#define SLY2_FONTF_H
#include "types.h"

struct FONTF {
    u8 unknown_0x0[4];
    /* 0x4 */ u8 dxChar;   /* LoadBuiltInFont: CFONT::dxChar */
    /* 0x5 */ u8 dxSpace;  /* CFONT::dxSpace */
    /* 0x6 */ u8 dy;       /* CFONT::lineHeight */
    /* 0x7 */ u8 fontk;    /* CFONT::fontk */
    /* 0x8 */ f32 rScale;  /* CFONT::scaleX and scaleY */
    /* 0xC */ u16 cglyff;  /* CFONT::cglyff: the entries of the glyph table */
};

struct GLYPH;
struct BMP;
struct CLUT;

/* what LoadBuiltInFont loads a font from: the table at 0x2BE320 (InitFonts) holds a pointer to one of these per built-in font */
struct FONTD {
    /* 0x0 */ const struct FONTF *pfontf;  /* the constant record: LoadBuiltInFont copies its fields into the CFONT */
    /* 0x4 */ const struct GLYPH *aglyff;  /* the glyph table, sorted by code (CFONT::aglyff) */
    /* 0x8 */ struct BMP *pbmp;            /* the font's bitmap: a copy of its header made at start-up (B_002DD520, B_002DD568) */
    /* 0xC */ struct CLUT *pclut;          /* its palette, a copy made at start-up (B_002DD500, B_002DD548) */
};

/* a static bitmap's .rodata block: the first 0x18 bytes of a BMP (LoadBitmap reads the same from a stream), then the FONTD of the
   font that draws with it (0x29A790 and 0x2A28D0; InitStaticBitmapA and B copy the template into the live headers) */
struct STATICFONT {
    /* 0x00 */ s32 oid;
    /* 0x04 */ s32 field_0x4;
    /* 0x08 */ s32 field_0x8;
    /* 0x0C */ s32 field_0xC;
    /* 0x10 */ s32 cbPixels;
    /* 0x14 */ const void *pvPixels;
    /* 0x18 */ struct FONTD fontd;
    u8 unknown_0x28[8];
};

/* retail's layout: checked by the PS2 build only (a host's pointers are wider) */
#if defined(__mips__)
typedef char check_FONTD_size[(sizeof(struct FONTD) == 0x10) ? 1 : -1];
typedef char check_STATICFONT_size[(sizeof(struct STATICFONT) == 0x30) ? 1 : -1];
#endif
#endif
