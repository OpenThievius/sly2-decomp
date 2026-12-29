/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CMOVIETEXT, a movie's text and the state its codes leave behind as it is read (0xA0 bytes: the arrays of locals in DrawRhythmHud and
   DrawMovieTextCharacter). InitCharacterMovieText and InitMovieText construct it, ReadMovieTextChar and RewindMovieText walk it,
   SetMovieTextBaseColor and CMovieText_UpdateFont set its colours, CMovieText_Draw places it. TEXTCHARACTER is the text character of a
   movie, MOVIEFONT (fbfont.h) a font the characters come from, MOVIEFONTSET the world object that holds those fonts. C and C++. */
#ifndef SLY2_CMOVIETEXT_H
#define SLY2_CMOVIETEXT_H
#include "sly2.h"
#include "rgba.h"
#include "vectorquad.h"

struct BLOT;
struct MOVIEFONT;

#define TEXT_JUSTIFY_CENTER 1   /* horizontalJustify and verticalJustify */

struct CMOVIETEXT {
    /* 0x00 */ u8 *text;
    /* 0x04 */ u8 *cursor;       /* the next character: ReadMovieTextChar */
    /* 0x08 */ struct MOVIEFONT *font;/* the font in use: CMovieText_ClineWrap and CMovieText_DxMaxLine measure with it */
    /* 0x0C */ struct MOVIEFONT *baseFont;
    /* 0x10 */ struct MOVIEFONT *markupFont; /* the one the codes switch to */
    /* 0x14 */ struct RGBA color;
    union {
        /* 0x18 */ struct RGBA baseColor;
        s32 baseColorWord;       /* the Init functions store it as one word */
    };
    /* 0x1C */ struct RGBA markupColor;
    /* 0x20 */ union VECTORQUAD addColor; /* CMovieText_UpdateFont: baseAddColor and color, at most 255 */
    /* 0x30 */ union VECTORQUAD mulColor; /* the same: baseMulColor, its alpha scaled by color's */
    /* 0x40 */ union VECTORQUAD baseAddColor;
    /* 0x50 */ union VECTORQUAD baseMulColor;
    /* 0x60 */ s32 fontChanged;  /* ReadMovieTextChar: the last character came after a code */
    /* 0x64 */ f32 originX;
    /* 0x68 */ f32 originY;
    /* 0x6C */ f32 x;            /* CMovieText_Draw: the place and size of its text box */
    /* 0x70 */ f32 y;
    /* 0x74 */ f32 width;        /* to wrap at, 0 for no wrapping */
    /* 0x78 */ f32 height;
    /* 0x7C */ f32 scaleX;
    /* 0x80 */ f32 scaleY;
    /* 0x84 */ f32 lineHeight;
    /* 0x88 */ f32 glyphScale;
    /* 0x8C */ s32 verticalJustify;
    /* 0x90 */ s32 horizontalJustify;
    /* 0x94 */ s32 order;
};

/* the world object that holds the movie fonts (SW::pfont): its character dictionary starts with the base font, and the markup font
   follows it */
struct MOVIEFONTSET {
    u8 unknown_0x0[0x54];
    /* 0x54 */ u8 *characters;
};

/* the text character of a movie the text is drawn for */
struct TEXTCHARACTER {
    u8 unknown_0x0[0x8];
    union {
        /* 0x08 */ struct BLOT *blot;
        s32 field_0x8;           /* DrawMovieTextCharacter hands it to the text's formatter */
    };
    u8 unknown_0xC[0x8];
    /* 0x14 */ s32 kind;         /* DrawMovieTextCharacter: 0 a string by its id, 1 a formatter by its id */
    /* 0x18 */ s32 id;
    /* 0x1C */ s32 color;
    /* 0x20 */ f32 lineHeight;
    /* 0x24 */ f32 width;
    /* 0x28 */ f32 height;
    /* 0x2C */ s32 horizontalJustify;
    /* 0x30 */ s32 verticalJustify;
};

#if defined(__mips__)
typedef char check_CMOVIETEXT_size[(sizeof(struct CMOVIETEXT) == 0xA0) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
float CMovieText_Dx(CMOVIETEXT *ptext);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct CTextBox;
struct RGBA;

extern "C" {
int CMovieText_ClineWrap(CMOVIETEXT *ptext);
void CMovieText_Draw(CMOVIETEXT *pmt, CTextBox *ptextbox, int order);
void CMovieText_UpdateFont(CMOVIETEXT *self);
unsigned char ReadMovieTextChar(CMOVIETEXT *text);
void SetMovieTextBaseColor(CMOVIETEXT *text, const RGBA *color);
}
#endif

#endif
