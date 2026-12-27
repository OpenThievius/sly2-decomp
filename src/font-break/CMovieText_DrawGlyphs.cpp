// SPDX-License-Identifier: GPL-3.0-or-later
#include "dmas.h"
#include "vifpacket.h"
#include "screen.h"
#include "cmovietext.h"
#include "shapecharacter.h"
#include "drawentry.h"
extern "C" {
unsigned char ReadMovieTextChar(CMOVIETEXT *text);
void RewindMovieText(CMOVIETEXT *, u8 *);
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
    *dmas->pllCur = DMA_TAG_RET;
    dmas->pwCur += 4;
}
void CMovieText_DrawGlyphs(CMOVIETEXT *text, MATRIX4 *pmat, SHAPEPARAM *pparam) {
    float adxLine[32];
    int packetStart = (int)(sptr)g_2dea28.pwCur;
    float lineHeight = text->lineHeight * text->scaleY * GS_LINES_PER_UNIT;
    int line = 0;
    float startX = pmat->mat[2][0];
    pparam->field_0x0 = 0;
    memset(adxLine, 0, 0x80);
    RewindMovieText(text, 0);
    int first;
    while ((first = ReadMovieTextChar(text)) != 0) {
        if (first == 10) {
            line += 1;
        } else {
            adxLine[line] += DxFromFontCh(text->font, first) * text->glyphScale;
        }
    }
    if (text->verticalJustify != 0) {
        float room = (text->height * text->scaleY * GS_LINES_PER_UNIT) - ((float)(line + 1) * lineHeight);
        if (text->verticalJustify == 2) {
            pmat->mat[2][1] += room;
        } else {
            pmat->mat[2][1] = pmat->mat[2][1] + room * 0.5f;
        }
    }
    RewindMovieText(text, 0);
    int grfSend = GLYPH_SEND_MATRIX | GLYPH_SEND_PARAM;
    int firstOfLine = 1;
    int emitted = 0;
    int limit = 2;
    float *pdxLine = adxLine;
    int ch;
    while ((ch = ReadMovieTextChar(text)) != 0) {
        if (text->fontChanged != 0) {
            limit = emitted + 3;
            grfSend |= GLYPH_SEND_PARAM;
        }
        if (ch == 10) {
            firstOfLine = 1;
            pdxLine += 1;
            pmat->mat[2][1] += lineHeight;
        } else {
            if (firstOfLine != 0) {
                if (text->horizontalJustify == 0) {
                    pmat->mat[2][0] = startX;
                } else {
                    float scale = text->scaleX;
                    float width = *pdxLine * scale * 0.8f;
                    float shift = text->width * scale * 0.8f;
                    if (text->horizontalJustify == 2) {
                        pmat->mat[2][0] = startX + (shift - width);
                    } else {
                        pmat->mat[2][0] = startX + (shift - width) * 0.5f;
                    }
                }
                firstOfLine = 0;
            }
            SHAPECHARACTER *glyph = PglyphFromFontCh(text->font, ch);
            if (glyph != 0) {
                int visible = 0;
                if (pmat->mat[2][0] >= g_2c40a8 && pmat->mat[2][0] <= g_2c40ac) {
                    float y = pmat->mat[2][1];
                    if (g_2c40b0 <= y && y <= g_2c40b4) {
                        visible = 1;
                    }
                }
                if (glyph->type != 0 && visible != 0) {
                    if (grfSend & GLYPH_SEND_PARAM) {
                        pparam->addColor = text->addColor.q;
                        pparam->mulColor = text->mulColor.q;
                    }
                    emitted += 1;
                    EmitGlyphDma(glyph, pmat, pparam, grfSend);
                    grfSend = emitted >= limit ? 0 : grfSend;
                }
                pmat->mat[2][0] += (DxFromFontCh(text->font, ch) * text->glyphScale * text->scaleX * 0.8f);
            }
        }
    }
    PadDmas(&g_2dea28);
    AddRet(&g_2dea28);
    DRAWENTRY *pentry = AddDrawEntry();
    pentry->kind = 0x15;
    pentry->zSort = pparam->base + (float)(text->order << 18);
    pentry->nExtra = 0;
    pentry->pqwPacket = (u32 *)(packetStart & 0x0FFFFFFF);
}
}
