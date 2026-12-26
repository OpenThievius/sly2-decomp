// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ee.h"
#include "dmas.h"
#include "cmovietext.h"
#include "ctextbox.h"
/* the affine block handed to CMovieText_BuildGsMatrix, cleared on construction: retail computes its
   address afresh for memset and for the call, which an inline constructor gives */
struct ZEROAFF { float f[8]; ZEROAFF() { memset(this, 0, sizeof(*this)); } };
struct PKT { int a; float b; unsigned c; int d; };
struct GPARAM { int a; int b; float f8; int c; QW q10; QW q20; };
extern "C" {
void SetMovieTextBaseColor(CMOVIETEXT *, RGBA *);
void CMovieText_BuildGsMatrix(CMOVIETEXT *, float *, float *);
void CMovieText_DrawGlyphs(CMOVIETEXT *, float *, GPARAM *);
void CopyQuadwords(void *, void *, int);
PKT *AddDrawEntry();
extern char B_002DF010[];
extern char B_00442210[];
extern QW g_2a2e10;
extern QW g_2a2e20;
extern DMAS g_2dea28;

static inline void DmaSkip(DMAS *d) { d->pwCur += 4; }
static inline void AddFlush(DMAS *d) { *d->pwCur = 0x11000000; d->pwCur += 1; }
static inline void AddDirect(DMAS *d, void *src, int count)
{
    while (((uptr)d->pwCur & 0xF) != 0xC) {
        *d->pwCur = 0;
        d->pwCur += 1;
    }
    *d->pwCur = 0x50000000 | count;
    d->pwCur += 1;
    CopyQuadwords(d->pwCur, src, count);
    d->pwCur += count * 4;
}
static inline void PadEnd(DMAS *d)
{
    while ((uptr)d->pwCur & 0xF) {
        *d->pwCur = 0;
        d->pwCur += 1;
    }
}

void CMovieText_Draw(CMOVIETEXT *pmt, CTextBox *pargs, int arg2)
{
    if (pargs != 0) {
        pmt->x = pargs->x;
        pmt->y = pargs->y;
        pmt->width = pargs->dx;
        pmt->height = pargs->dy;
        pmt->horizontalJustify = pargs->justH;
        pmt->verticalJustify = pargs->justV;
        pmt->order = arg2;
        RGBA color = *(RGBA *)pargs->rgba;
        SetMovieTextBaseColor(pmt, &color);
        ZEROAFF aff;
        aff.f[3] = pmt->scaleY * pmt->glyphScale;
        aff.f[4] = pmt->x;
        aff.f[0] = pmt->scaleX * pmt->glyphScale;
        aff.f[5] = pmt->y + pmt->lineHeight * pmt->scaleY;
        float matrix[16];
        CMovieText_BuildGsMatrix(pmt, matrix, aff.f);
        GPARAM param;
        param.q10 = g_2a2e10;
        param.q20 = g_2a2e20;
        param.f8 = 16.0f;
        CMovieText_DrawGlyphs(pmt, matrix, &param);
        unsigned *tag = g_2dea28.pwCur;
        *(s64 *)tag = 0x10000000;
        DmaSkip(&g_2dea28);
        AddFlush(&g_2dea28);
        AddDirect(&g_2dea28, B_00442210, 3);
        AddDirect(&g_2dea28, B_002DF010, 0x25);
        AddFlush(&g_2dea28);
        PadEnd(&g_2dea28);
        *tag = *tag | (int)((((sptr)g_2dea28.pwCur - (sptr)tag) >> 4) - 1);
        *(s64 *)g_2dea28.pwCur = 0x60000000;
        g_2dea28.pwCur += 4;
        PKT *p = AddDrawEntry();
        p->a = 0x15;
        p->b = (float)(pmt->order << 18);
        p->c = EE_PHYSICAL((uptr)tag);
        p->d = 0;
    }
}
}
