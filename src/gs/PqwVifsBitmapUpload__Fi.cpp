// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bmp.h"
#include "stackframe.h"
#include "gifs.h"
#include "vifs.h"

struct QWL { s64 lo; s64 hi; };
/* the stack allocator's scope (stackframe.h) */
struct SFRAME { int unknown_0x0; QW *packet; u8 unknown_0x8[8]; };
/* the GSB, the ZPR (zpr.h) as far as the upload reads it: its next free block, and the word it is compared with */
struct GSB { u8 unknown_0x0[4]; int cursor; int limit; };
extern "C" {
void AllocStack__4DMASi(VIFS *, int);
void AddDmaCnt__4DMAS(VIFS *);
void AddVifFlush__4VIFS(VIFS *);
void Reset__4DMAS(GIFS *);
void AllocStatic__4DMASiP2QW(GIFS *, int, QW *);
int AllocZpr(GSB *, int);
void BuildClutTex2__FP4CLUTi(CLUT *, int);
void BuildClutGifs__FP4CLUTiP4GIFS(CLUT *, int, GIFS *);
void BuildBmpTex0__FP3BMPi(BMP *, int);
void BuildBmpGifs__FP3BMPiP4GIFS(BMP *, int, GIFS *);
void Detach__4DMASPiPP2QW(GIFS *, int *, QW **);
void AddVifDirect__4VIFSiP2QWi(VIFS *, int, QW *, int);
void AddVifDirectRefs__4VIFSiP2QWi(VIFS *, int, QW *, int);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void PackAD__4GIFSll(GIFS *, s64, s64);
void AddPrimEnd__4GIFS(GIFS *);
void EndDmaCnt__4DMAS(VIFS *);
void AddDmaRet__4DMAS(VIFS *);
void DMAS_DetachCopyPermanent(VIFS *, int, int, int *);
extern int B_003DCF98;
extern int B_003DCF9C;
extern int B_003DCFF0;      /* the bitmaps' count */
extern BMP *B_003DCFF4;
extern int B_003DCFF8;      /* the palettes' count */
extern CLUT *B_003DCFFC;
}

/* the GS registers, by the number an A+D write names them with */
enum {
    GS_TEXFLUSH = 0x3F
};

/* a GIF tag's register descriptors */
enum {
    GIF_REG_AD = 0xE
};

#define GIF_TAG_EOP 0x8000          /* a GIF tag's end-of-packet bit */
#define UPLOAD_PACKET_QUADWORDS 10   /* what one image's register writes take */

/* Sets the end-of-packet bit of the image tag the packet ends with. */
static inline void EndPacketAtLastTag(GIFS *gifs)
{
    QWL *imageTag = (QWL *)gifs->pbCur - 1;
    imageTag->lo = imageTag->lo | GIF_TAG_EOP;
}

/* Builds a permanent VIF packet that uploads a group's palettes and bitmaps and flushes the texture cache: its address, or 0 when
   the group is empty. */
extern "C" int PqwVifsBitmapUpload__Fi(GSB *gsb, int group)
{
    GIFS gifs;
    int result = 0;
    VIFS vifs;
    SFRAME frame;
    QW packetMemory[UPLOAD_PACKET_QUADWORDS];
    int packetQuadwords;
    QW *packet;
    int index = 0;
    int cursorStart = gsb->cursor;
    CStackFrame_Construct(&frame);
    AllocStack__4DMASi(&vifs, (B_003DCF9C * 3 + B_003DCF98) * 10 + 4);
    AddDmaCnt__4DMAS(&vifs);
    AddVifFlush__4VIFS(&vifs);
    for (index = 0; index < B_003DCFF8; index++) {
        CLUT *palette = &B_003DCFFC[index];
        if (palette->group == group) {
            Reset__4DMAS(&gifs);
            AllocStatic__4DMASiP2QW(&gifs, UPLOAD_PACKET_QUADWORDS, packetMemory);
            int block = AllocZpr(gsb, palette->iblock);
            BuildClutTex2__FP4CLUTi(palette, block);
            BuildClutGifs__FP4CLUTiP4GIFS(palette, block, &gifs);
            EndPacketAtLastTag(&gifs);
            Detach__4DMASPiPP2QW(&gifs, &packetQuadwords, &packet);
            AddVifDirect__4VIFSiP2QWi(&vifs, packetQuadwords, packet, 0);
            AddVifDirectRefs__4VIFSiP2QWi(&vifs, palette->cb2, (QW *)palette->pqw2, 0);
        }
    }
    for (index = 0; index < B_003DCFF0; index++) {
        BMP *bitmap = &B_003DCFF4[index];
        if (group == bitmap->bmpk) {
            Reset__4DMAS(&gifs);
            AllocStatic__4DMASiP2QW(&gifs, UPLOAD_PACKET_QUADWORDS, packetMemory);
            int block = AllocZpr(gsb, bitmap->iblock);
            BuildBmpTex0__FP3BMPi(bitmap, block);
            BuildBmpGifs__FP3BMPiP4GIFS(bitmap, block, &gifs);
            EndPacketAtLastTag(&gifs);
            Detach__4DMASPiPP2QW(&gifs, &packetQuadwords, &packet);
            AddVifDirect__4VIFSiP2QWi(&vifs, packetQuadwords, packet, 0);
            AddVifDirectRefs__4VIFSiP2QWi(&vifs, bitmap->cqw, (QW *)bitmap->pvPixels, 0);
        }
    }
    if (cursorStart < gsb->cursor) {
        Reset__4DMAS(&gifs);
        AllocStatic__4DMASiP2QW(&gifs, UPLOAD_PACKET_QUADWORDS, packetMemory);
        AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
        PackAD__4GIFSll(&gifs, GS_TEXFLUSH, 0);
        AddPrimEnd__4GIFS(&gifs);
        Detach__4DMASPiPP2QW(&gifs, &packetQuadwords, &packet);
        AddVifDirect__4VIFSiP2QWi(&vifs, packetQuadwords, packet, 0);
        AddVifFlush__4VIFS(&vifs);
        EndDmaCnt__4DMAS(&vifs);
        AddDmaRet__4DMAS(&vifs);
        DMAS_DetachCopyPermanent(&vifs, 0, 0, &result);
    }
    int packetAddress = result;
    CStackFrame_Destructor(&frame, 2);
    return packetAddress;
}
