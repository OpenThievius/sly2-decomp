// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ee.h"
#include "dmas.h"
#include "vifpacket.h"
#include "drawentry.h"
#include "shapecharacter.h"
#include "cmovietext.h"
#include "ctextbox.h"
/* the transform CMovieText_BuildGsMatrix takes, cleared on construction */
struct ZEROAFFINE { float f[8]; ZEROAFFINE() { memset(this, 0, sizeof(*this)); } };
extern "C" {
struct RGBA;
void SetMovieTextBaseColor(CMOVIETEXT *text, const RGBA *color);
void CMovieText_BuildGsMatrix(CMOVIETEXT *, float *, float *);
void CMovieText_DrawGlyphs(CMOVIETEXT *, float *, SHAPEPARAM *);
void CopyQuadwords(s128 *destination, s128 *source, s32 count);
DRAWENTRY *AddDrawEntry();
extern char g_gifsClearDepth[];
extern char g_aqwDitherGifs[];
extern QW g_2a2e10;
extern QW g_2a2e20;
extern DMAS g_2dea28;

static inline void SkipDmaTag(DMAS *d) { d->pwCur += 4; }
static inline void AddFlush(DMAS *d) { *d->pwCur = VIF_CODE_FLUSH; d->pwCur += 1; }
static inline void AddDirect(DMAS *d, void *src, int count)
{
    while (((uptr)d->pwCur & 0xF) != 0xC) {
        *d->pwCur = 0;
        d->pwCur += 1;
    }
    *d->pwCur = VIF_CODE_DIRECT | count;
    d->pwCur += 1;
    CopyQuadwords((s128 *)d->pwCur, (s128 *)src, count);
    d->pwCur += count * 4;
}
static inline void PadEnd(DMAS *d)
{
    while ((uptr)d->pwCur & 0xF) {
        *d->pwCur = 0;
        d->pwCur += 1;
    }
}

void CMovieText_Draw(CMOVIETEXT *pmt, CTextBox *ptextbox, int order)
{
    if (ptextbox != 0) {
        pmt->x = ptextbox->x;
        pmt->y = ptextbox->y;
        pmt->width = ptextbox->dx;
        pmt->height = ptextbox->dy;
        pmt->horizontalJustify = ptextbox->justH;
        pmt->verticalJustify = ptextbox->justV;
        pmt->order = order;
        RGBA color = *(RGBA *)ptextbox->rgba;
        SetMovieTextBaseColor(pmt, &color);
        ZEROAFFINE xf;
        xf.f[3] = pmt->scaleY * pmt->glyphScale;
        xf.f[4] = pmt->x;
        xf.f[0] = pmt->scaleX * pmt->glyphScale;
        xf.f[5] = pmt->y + pmt->lineHeight * pmt->scaleY;
        float matrix[16];
        CMovieText_BuildGsMatrix(pmt, matrix, xf.f);
        SHAPEPARAM param;
        param.addColor = g_2a2e10;
        param.mulColor = g_2a2e20;
        param.base = 16.0f;
        CMovieText_DrawGlyphs(pmt, matrix, &param);
        unsigned *tag = g_2dea28.pwCur;
        *(s64 *)tag = DMA_TAG_CNT;
        SkipDmaTag(&g_2dea28);
        AddFlush(&g_2dea28);
        AddDirect(&g_2dea28, g_aqwDitherGifs, 3);
        AddDirect(&g_2dea28, g_gifsClearDepth, 0x25);
        AddFlush(&g_2dea28);
        PadEnd(&g_2dea28);
        *tag = *tag | (int)((((sptr)g_2dea28.pwCur - (sptr)tag) >> 4) - 1);
        *(s64 *)g_2dea28.pwCur = DMA_TAG_RET;
        g_2dea28.pwCur += 4;
        DRAWENTRY *pentry = AddDrawEntry();
        pentry->kind = 0x15;
        pentry->zSort = (float)(pmt->order << 18);
        pentry->pqwPacket = (u32 *)EE_PHYSICAL((uptr)tag);
        pentry->nExtra = 0;
    }
}
}
