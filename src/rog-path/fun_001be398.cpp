// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "gifs.h"
#include "zpr.h"
#include "rogwindow.h"
struct GSTEX0 {
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
};
extern "C" {
void AllocStatic__4DMASiP2QW(DMAS *, s32, QW *);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void PackAD__4GIFSll(GIFS *, s64, s64);
void PackXYZ__4GIFSiii(GIFS *, int, int, s64);
void AddPrimEnd__4GIFS(GIFS *);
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
    tex0->TBP0 = block;
    tex0->TBW = bufferWidth;
    tex0->PSM = 0;
    tex0->TW = NLog2__FUi(window->width);
    tex0->TH = NLog2__FUi(window->height);
    tex0->TCC = 1;
    int framePage = block >> 5;
    int depthPage = ((s32)(sptr)zpr->field_0x8 - 0x100) >> 5;
    GIFS gifs;
    QW packet[0x40];
    int left = 0x800 - window->width / 2;
    int top = 0x800 - window->height / 2;
    AllocStatic__4DMASiP2QW(&gifs, 0x40, packet);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, 0xE);
    PackAD__4GIFSll(&gifs, 0x4C, framePage | ((s64)BufferWidthFromPixels(window->width) << 16));
    PackAD__4GIFSll(&gifs, 0x4E, depthPage | 0x30000000);
    PackAD__4GIFSll(&gifs, 0x18, (left << 4) | ((s64)(top << 4) << 32));
    PackAD__4GIFSll(&gifs, 0x40, ((s64)(window->width - 1) << 16) | ((s64)(window->height - 1) << 48));
    PackAD__4GIFSll(&gifs, 0x47, 0x30000);
    PackAD__4GIFSll(&gifs, 1, 0);
    AddPrimPack__4GIFSiiUl(&gifs, 6, 1, 5);
    for (int x = left; x < left + window->width; x += 0x20) {
        PackXYZ__4GIFSiii(&gifs, x << 4, top << 4, 0);
        PackXYZ__4GIFSiii(&gifs, (x + 0x20) << 4, (top + window->height) << 4, 0);
    }
    AddPrimEnd__4GIFS(&gifs);
    DMAS_DetachCopyPermanent(&gifs, &window->cqwTarget, 0, (void **)&window->aqwTarget);
    AllocStatic__4DMASiP2QW(&gifs, 0x40, packet);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, 0xE);
    PackAD__4GIFSll(&gifs, 6, window->tex0);
    PackAD__4GIFSll(&gifs, 0x14, 0x60);
    PackAD__4GIFSll(&gifs, 8, 5);
    AddPrimEnd__4GIFS(&gifs);
    DMAS_DetachCopyPermanent(&gifs, &window->cqwTexture, 0, (void **)&window->aqwTexture);
}
