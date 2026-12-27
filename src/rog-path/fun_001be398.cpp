// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "gifs.h"
#include "zpr.h"
#include "rogwindow.h"
#include "gstex0.h"
#include "gsreg.h"

/* the middle of the GS's primitive coordinates, in pixels */
#define GS_CENTRE 0x800
#define CQW_PACKET 0x40
extern "C" {
void AllocStatic__4DMASiP2QW(DMAS *, s32, QW *);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void PackAD__4GIFSll(GIFS *, s64, s64);
void AddGifXyzEntry(GIFS *, int, int, s64);
void EndGifPacket(GIFS *);
void DMAS_DetachCopyPermanent(DMAS *, int *, void **, void **);
int AllocZpr(ZPR *, int);
unsigned NLog2__FUi(unsigned);
}

/* the buffer width field of FRAME and TEX0: units of 64 pixels, at least one */
static inline int BufferWidthFromPixels(int width)
{
    int clamped = 64;
    if (clamped < width)
        clamped = width;
    return clamped / 64;
}

/* blocks of a 32-bit target: a block holds 8 x 8 pixels */
// steer-ok: retail divides by a register that holds 64 (div, break 7), which only a parameter gives; the division by a literal 64 is a shift and scores 20
static inline int BlockCount(int width, int height, int pixelsPerBlock)
{
    return width * height / pixelsPerBlock;
}

extern "C" void func_001BE398(ROGWINDOW *window, ZPR *zpr)
{
    window->width = 0x80;
    window->height = 0x80;
    int bufferWidth = BufferWidthFromPixels(window->width);
    int block = AllocZpr(zpr, BlockCount(window->width, window->height, 64));
    GSTEX0 *tex0 = (GSTEX0 *)&window->tex0;
    tex0->tbp0 = block;
    tex0->tbw = bufferWidth;
    tex0->psm = 0;
    tex0->tw = NLog2__FUi(window->width);
    tex0->th = NLog2__FUi(window->height);
    tex0->tcc = 1;
    int framePage = block >> 5;
    int depthPage = ((s32)(sptr)zpr->field_0x8 - 0x100) >> 5;
    GIFS gifs;
    QW packet[CQW_PACKET];
    int left = GS_CENTRE - window->width / 2;
    int top = GS_CENTRE - window->height / 2;
    AllocStatic__4DMASiP2QW(&gifs, CQW_PACKET, packet);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GSREG_FRAME_1, framePage | ((s64)BufferWidthFromPixels(window->width) << 16));
    PackAD__4GIFSll(&gifs, GSREG_ZBUF_1, depthPage | 0x30000000);
    PackAD__4GIFSll(&gifs, GSREG_XYOFFSET_1, (left << 4) | ((s64)(top << 4) << 32));
    PackAD__4GIFSll(&gifs, GSREG_SCISSOR_1, ((s64)(window->width - 1) << 16) | ((s64)(window->height - 1) << 48));
    PackAD__4GIFSll(&gifs, GSREG_TEST_1, GS_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    PackAD__4GIFSll(&gifs, GSREG_RGBAQ, 0);
    AddPrimPack__4GIFSiiUl(&gifs, 6, 1, 5);
    for (int x = left; x < left + window->width; x += 0x20) {
        AddGifXyzEntry(&gifs, x << 4, top << 4, 0);
        AddGifXyzEntry(&gifs, (x + 0x20) << 4, (top + window->height) << 4, 0);
    }
    EndGifPacket(&gifs);
    DMAS_DetachCopyPermanent(&gifs, &window->cqwTarget, 0, (void **)&window->aqwTarget);
    AllocStatic__4DMASiP2QW(&gifs, CQW_PACKET, packet);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GSREG_TEX0_1, window->tex0);
    PackAD__4GIFSll(&gifs, GSREG_TEX1_1, 0x60);
    PackAD__4GIFSll(&gifs, GSREG_CLAMP_1, 5);
    EndGifPacket(&gifs);
    DMAS_DetachCopyPermanent(&gifs, &window->cqwTexture, 0, (void **)&window->aqwTexture);
}
