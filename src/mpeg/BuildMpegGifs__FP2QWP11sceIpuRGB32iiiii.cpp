#include "types.h"
#include "ee.h"
#include "cmpeg.h"
// SPDX-License-Identifier: GPL-3.0-or-later
#ifdef __mips__
struct GIFS { u8 unknown_0x0[0x30]; };
#else
/* a host's GIFS is 0x40 bytes (8-byte pointers and vptr): the constructor writes all of it */
struct GIFS { u8 unknown_0x0[0x40] __attribute__((aligned(8))); };
#endif
extern "C" {
GIFS *__4GIFS(GIFS *);
void AllocStatic__4DMASiP2QW(GIFS *, int, QW *);
void AddDmaCnt__4DMAS(GIFS *);
void AddDmaEnd__4DMAS(GIFS *);
void AddDmaRefs__4DMASiP2QW(GIFS *, int, int);
void Detach__4DMASPiPP2QW(GIFS *, int *, QW **);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void AddPrimEnd__4GIFS(GIFS *);
void AddImage__4GIFSi(GIFS *, int);
void PackAD__4GIFSll(GIFS *, s64, s64);

void BuildMpegGifs__FP2QWP11sceIpuRGB32iiiii(CMpeg *pmpeg)
{
    GIFS gifs;
    int cbRow;
    int cbCol;
    sptr ibImage = (sptr)pmpeg->pbBuffer + 0x285A80;
    cbRow = pmpeg->uFrame / 16;
    cbCol = pmpeg->vFrame / 16;
    __4GIFS(&gifs);
    AllocStatic__4DMASiP2QW(&gifs, 0x22D6, (QW *)(pmpeg->pbBuffer + 0x3F8E80));
    AddDmaCnt__4DMAS(&gifs);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, 0xE);
    PackAD__4GIFSll(&gifs, 0x50, 0xC180L << 0x24);
    PackAD__4GIFSll(&gifs, 0x52, (0x8000L << 0x15) | 0x10);
    for (int row = 0; row < cbRow; row++) {
        for (int col = 0; col < cbCol; col++) {
            AddPrimPack__4GIFSiiUl(&gifs, 0, 1, 0xE);
            PackAD__4GIFSll(&gifs, 0x51, ((s64)row << 0x24) | ((s64)(col * 0x10) << 0x30));
            PackAD__4GIFSll(&gifs, 0x53, 0);
            AddImage__4GIFSi(&gifs, 0x40);
            AddDmaRefs__4DMASiP2QW(&gifs, 0x40, EE_PHYSICAL(ibImage));
            ibImage += 0x400;
        }
    }
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, 0xE);
    PackAD__4GIFSll(&gifs, 0x3F, 0);
    PackAD__4GIFSll(&gifs, 0x61, 0);
    AddPrimEnd__4GIFS(&gifs);
    AddDmaEnd__4DMAS(&gifs);
    Detach__4DMASPiPP2QW(&gifs, 0, 0);
}
}
