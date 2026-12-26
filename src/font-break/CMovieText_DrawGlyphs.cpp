// SPDX-License-Identifier: GPL-3.0-or-later
#include "dmas.h"
#include "screen.h"
struct Text_216750 {
    char pad0[8]; void *font; char pad0C[0x14]; QW row20; QW row30; char pad40[0x20]; int hasOutline; char pad64[0x10];
    float roomX; float roomY; float scaleX; float scaleA; float scaleB; float dxScale; int centerY; int centerX; int endPadding;
};
struct Dest_216750 { int word0; float unknown_0x4; float depth; char pad0C[4]; QW row10; QW row20; };
struct Ctx_216750 { char pad0[0x20]; float x; float y; };
struct Glyph_216750 { char pad0[4]; int dma; };
struct Slot_216750 { int tag; float value; int address; int zero; };
extern "C" {
int ReadMovieTextChar(Text_216750 *);
void RewindMovieText(Text_216750 *, int);
float DxFromFontCh(void *, int);
void EmitGlyphDma(Glyph_216750 *, Ctx_216750 *, Dest_216750 *, int);
Slot_216750 *AddDrawEntry();
Glyph_216750 *PglyphFromFontCh(void *, int);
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
void CMovieText_DrawGlyphs(Text_216750 *text, Ctx_216750 *ctx, Dest_216750 *dest) {
    float lineWidth[32];
    int cursorAtStart = (int)(sptr)g_2dea28.pwCur;
    float lineHeight = text->scaleB * text->scaleA * GS_LINES_PER_UNIT;
    int line = 0;
    float startX = ctx->x;
    dest->word0 = 0;
    memset(lineWidth, 0, 0x80);
    RewindMovieText(text, 0);
    int first;
    while ((first = ReadMovieTextChar(text)) != 0) {
        if (first == 10) {
            line += 1;
        } else {
            lineWidth[line] += DxFromFontCh(text->font, first) * text->dxScale;
        }
    }
    if (text->centerY != 0) {
        float room = (text->roomY * text->scaleA * GS_LINES_PER_UNIT) - ((float)(line + 1) * lineHeight);
        if (text->centerY == 2) {
            ctx->y = ctx->y + room;
        } else {
            ctx->y = ctx->y + room * 0.5f;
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
        if (text->hasOutline != 0) {
            limit = emitted + 3;
            flags |= 2;
        }
        if (ch == 10) {
            firstOfLine = 1;
            widthPointer += 1;
            ctx->y = ctx->y + lineHeight;
        } else {
            if (firstOfLine != 0) {
                if (text->centerX == 0) {
                    ctx->x = startX;
                } else {
                    float scale = text->scaleX;
                    float width = *widthPointer * scale * 0.8f;
                    float shift = text->roomX * scale * 0.8f;
                    if (text->centerX == 2) {
                        ctx->x = startX + (shift - width);
                    } else {
                        ctx->x = startX + (shift - width) * 0.5f;
                    }
                }
                firstOfLine = 0;
            }
            Glyph_216750 *glyph = PglyphFromFontCh(text->font, ch);
            if (glyph != 0) {
                int visible = 0;
                if (ctx->x >= g_2c40a8 && ctx->x <= g_2c40ac) {
                    float y = ctx->y;
                    if (g_2c40b0 <= y && y <= g_2c40b4) {
                        visible = 1;
                    }
                }
                if (glyph->dma != 0 && visible != 0) {
                    if (flags & 2) {
                        dest->row10 = text->row20;
                        dest->row20 = text->row30;
                    }
                    emitted += 1;
                    EmitGlyphDma(glyph, ctx, dest, flags);
                    flags = emitted >= limit ? 0 : flags;
                }
                ctx->x = ctx->x + (DxFromFontCh(text->font, ch) * text->dxScale * text->scaleX * 0.8f);
            }
        }
    }
    PadDmas(&g_2dea28);
    AddRet(&g_2dea28);
    Slot_216750 *slot = AddDrawEntry();
    slot->tag = 0x15;
    slot->value = dest->depth + (float)(text->endPadding << 18);
    slot->zero = 0;
    slot->address = cursorAtStart & 0x0FFFFFFF;
}
}
