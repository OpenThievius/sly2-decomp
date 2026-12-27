/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SHAPECHARACTER, a shape character of a movie (DrawMovieCharacter's kind 1; a glyph of a font is one too), and SHAPEPARAM, the three
   quadwords DrawMovieShapeCharacter and EmitGlyphDma send to VU1 with it. */
#ifndef SLY2_SHAPECHARACTER_H
#define SLY2_SHAPECHARACTER_H
#include "types.h"

struct BLOT;

struct SHAPECHARACTER {
    /* 0x00 */ s32 idChar;
    /* 0x04 */ s32 type;           /* CMovieText_DrawGlyphs draws a glyph only when it is not 0 */
    /* 0x08 */ struct BLOT *pblot;
    u8 unknown_0xC[0x6];
    /* 0x12 */ u16 count;          /* 2 or more: SHAPEPARAM::kind is 1 */
    /* 0x14 */ s32 limit;
    u8 unknown_0x18[0x4];
    /* 0x1C */ s32 call;           /* the shape's packet */
};

/* what EmitGlyphDma sends with a glyph besides its packet call */
#define GLYPH_SEND_MATRIX 1     /* the whole matrix, not only its translation row */
#define GLYPH_SEND_PARAM 2      /* SHAPEPARAM, sent anyway for a shape that needs it */

struct SHAPEPARAM {
    /* 0x00 */ s32 field_0x0;
    /* 0x04 */ s32 kind;
    /* 0x08 */ f32 base;           /* the character's place inside its blot (DRAWENTRY::order) */
    /* 0x0C */ s32 limit;
    /* 0x10 */ QW addColor;        /* CMovieText_DrawGlyphs copies the text's two colours */
    union {
        /* 0x20 */ QW mulColor;
        struct {
            u8 unknown_0x20[0xC];
            /* 0x2C */ f32 cutoff; /* the alpha: DrawMovieShapeCharacter turns it into limit when the shape fades */
        };
    };
};
#endif
