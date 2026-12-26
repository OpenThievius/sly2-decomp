// SPDX-License-Identifier: GPL-3.0-or-later
#include "dmas.h"
#include "screen.h"
#include "cmovietext.h"
#include "shapecharacter.h"
#include "drawentry.h"
extern "C" {
int ReadMovieTextChar(CMOVIETEXT *);
void RewindMovieText(CMOVIETEXT *, int);
float DxFromFontCh(void *, int);
void EmitGlyphDma(SHAPECHARACTER *, MATRIX4 *, SHAPEPARAM *, int);
DRAWENTRY *AddDrawEntry();
SHAPECHARACTER *PglyphFromFontCh(void *, int);
void *memset(void *, int, unsigned);
extern float g_2c40a8, g_2c40ac, g_2c40b0, g_2c40b4;
extern DMAS g_2dea28;
static inline void PadDmas(DMAS *dmas)
{
    while ((uptr)dmas->pwCur & 0xF) {
        *dmas->pwCur = 0;
        dmas->pwCur++;
    }
}
static inline void AddRet(DMAS *dmas)
{
    *dmas->pllCur = 0x60000000;
    dmas->pwCur += 4;
}
void CMovieText_DrawGlyphs(CMOVIETEXT *text, MATRIX4 *ctx, SHAPEPARAM *dest) {
    float lineWidth[32];
    int cursorAtStart = (int)(sptr)g_2dea28.pwCur;
    float lineHeight = text->lineHeight * text->scaleY * GS_LINES_PER_UNIT;
    int line = 0;
    float startX = ctx->mat[2][0];
    dest->field_0x0 = 0;
    memset(lineWidth, 0, 0x80);
    RewindMovieText(text, 0);
    int first;
    while ((first = ReadMovieTextChar(text)) != 0) {
        if (first == 10) {
            line += 1;
        } else {
            lineWidth[line] += DxFromFontCh(text->font, first) * text->glyphScale;
        }
    }
    if (text->verticalJustify != 0) {
        float room = (text->height * text->scaleY * GS_LINES_PER_UNIT) - ((float)(line + 1) * lineHeight);
        if (text->verticalJustify == 2) {
            ctx->mat[2][1] += room;
        } else {
            ctx->mat[2][1] = ctx->mat[2][1] + room * 0.5f;
        }
    }
    RewindMovieText(text, 0);
    int flags = 3;
    int firstOfLine = 1;
    int emitted = 0;
    int limit = 2;
    float *widthPointer = lineWidth;
    int ch;
    while ((ch = ReadMovieTextChar(text)) != 0) {
        if (text->fontChanged != 0) {
            limit = emitted + 3;
            flags |= 2;
        }
        if (ch == 10) {
            firstOfLine = 1;
            widthPointer += 1;
            ctx->mat[2][1] += lineHeight;
        } else {
            if (firstOfLine != 0) {
                if (text->horizontalJustify == 0) {
                    ctx->mat[2][0] = startX;
                } else {
                    float scale = text->scaleX;
                    float width = *widthPointer * scale * 0.8f;
                    float shift = text->width * scale * 0.8f;
                    if (text->horizontalJustify == 2) {
                        ctx->mat[2][0] = startX + (shift - width);
                    } else {
                        ctx->mat[2][0] = startX + (shift - width) * 0.5f;
                    }
                }
                firstOfLine = 0;
            }
            SHAPECHARACTER *glyph = PglyphFromFontCh(text->font, ch);
            if (glyph != 0) {
                int visible = 0;
                if (ctx->mat[2][0] >= g_2c40a8 && ctx->mat[2][0] <= g_2c40ac) {
                    float y = ctx->mat[2][1];
                    if (g_2c40b0 <= y && y <= g_2c40b4) {
                        visible = 1;
                    }
                }
                if (glyph->type != 0 && visible != 0) {
                    if (flags & 2) {
                        dest->addColor = text->addColor.q;
                        dest->mulColor = text->mulColor.q;
                    }
                    emitted += 1;
                    EmitGlyphDma(glyph, ctx, dest, flags);
                    flags = emitted >= limit ? 0 : flags;
                }
                ctx->mat[2][0] += (DxFromFontCh(text->font, ch) * text->glyphScale * text->scaleX * 0.8f);
            }
        }
    }
    PadDmas(&g_2dea28);
    AddRet(&g_2dea28);
    DRAWENTRY *slot = AddDrawEntry();
    slot->kind = 0x15;
    slot->zSort = dest->base + (float)(text->order << 18);
    slot->nExtra = 0;
    slot->pqwPacket = (u32 *)(cursorAtStart & 0x0FFFFFFF);
}
}
