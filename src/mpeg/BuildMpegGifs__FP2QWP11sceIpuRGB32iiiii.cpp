// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
#include "cmpeg.h"

/* gifs.h's GIFS as plain memory, constructed by hand after the picture's address is worked out */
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

/* the GS registers, by the number an A+D write names them with */
enum {
    GS_TEXFLUSH = 0x3F,
    GS_BITBLTBUF = 0x50,
    GS_TRXPOS = 0x51,
    GS_TRXREG = 0x52,
    GS_TRXDIR = 0x53,
    GS_FINISH = 0x61
};

/* a GIF tag's register descriptors */
enum {
    GIF_REG_AD = 0xE
};

/* where the parts of the movie buffer (CMpeg::pbBuffer) are */
#define MOVIE_BUFFER_PICTURE 0x285A80
#define MOVIE_BUFFER_UPLOAD_PACKET 0x3F8E80
#define UPLOAD_PACKET_QUADWORDS 0x22D6

/* the decoded picture: macroblocks of 16 by 16 pixels of 32 bits, column after column */
#define MACROBLOCK_SIZE 16
#define MACROBLOCK_BYTES 0x400
#define MACROBLOCK_QUADWORDS 0x40

/* Builds the packet that uploads the decoded picture to GS memory, a macroblock at a time. */
void BuildMpegGifs__FP2QWP11sceIpuRGB32iiiii(CMpeg *mpeg)
{
    GIFS gifs;
    int columnCount;
    int rowCount;
    sptr macroblock = (sptr)mpeg->pbBuffer + MOVIE_BUFFER_PICTURE;
    columnCount = mpeg->uFrame / MACROBLOCK_SIZE;
    rowCount = mpeg->vFrame / MACROBLOCK_SIZE;
    __4GIFS(&gifs);
    AllocStatic__4DMASiP2QW(&gifs, UPLOAD_PACKET_QUADWORDS, (QW *)(mpeg->pbBuffer + MOVIE_BUFFER_UPLOAD_PACKET));
    AddDmaCnt__4DMAS(&gifs);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_BITBLTBUF, 0xC180L << 0x24);
    PackAD__4GIFSll(&gifs, GS_TRXREG, ((s64)MACROBLOCK_SIZE << 32) | MACROBLOCK_SIZE);
    for (int column = 0; column < columnCount; column++) {
        for (int row = 0; row < rowCount; row++) {
            AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
            PackAD__4GIFSll(&gifs, GS_TRXPOS, ((s64)column << 0x24) | ((s64)(row * MACROBLOCK_SIZE) << 0x30));
            PackAD__4GIFSll(&gifs, GS_TRXDIR, 0);
            AddImage__4GIFSi(&gifs, MACROBLOCK_QUADWORDS);
            AddDmaRefs__4DMASiP2QW(&gifs, MACROBLOCK_QUADWORDS, EE_PHYSICAL(macroblock));
            macroblock += MACROBLOCK_BYTES;
        }
    }
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_TEXFLUSH, 0);
    PackAD__4GIFSll(&gifs, GS_FINISH, 0);
    AddPrimEnd__4GIFS(&gifs);
    AddDmaEnd__4DMAS(&gifs);
    Detach__4DMASPiPP2QW(&gifs, 0, 0);
}
}
