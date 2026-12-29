// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bmp.h"
#include "stackframe.h"
#include "gifs.h"
#include "vifs.h"
#include "dmatag.h"
#include "zpr.h"
#include "shd_api.h"
#include "vifs_api.h"

/* a scope of the stack allocator (stackframe.h) */
struct UPLOADSCOPE { int unknown_0x0; QW *packet; u8 unknown_0x8[8]; };
extern "C" {
struct DMAS;
void AllocateTempPacketBuffer(DMAS *dmas, int quadwordCount);
struct DMAS;
void AddDmaCnt__4DMAS(DMAS *dmas);
sptr WriteVifFlush(VIFS *vifs);
struct DMAS;
void Reset__4DMAS(DMAS *dmas);
struct DMAS;
void AllocStatic__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *memory);
int AllocZpr(ZPR *, int);
void BuildClutTex2__FP4CLUTi(CLUT *, int);
void DetachPacketBuffer(DMAS *dmas, u32 *quadwordCount, QW **quadwords);
void AddVifDirect__4VIFSiP2QWi(VIFS *, int, QW *, int);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void PackAD__4GIFSll(GIFS *, s64, s64);
void EndGifPacket(GIFS *);
struct DMAS;
void EndDmaCnt__4DMAS(DMAS *dmas);
struct DMAS;
void AddDmaRet__4DMAS(DMAS *dmas);
void DMAS_DetachCopyPermanent(VIFS *, int, int, int *);
extern int g_cbmpUploadMax;
extern int B_003DCF9C;
extern int g_cbmp;      /* the bitmaps' count */
extern BMP *g_abmp;
extern int g_cpalette;      /* the palettes' count */
extern CLUT *g_apalette;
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
    DMATAG *imageTag = (DMATAG *)gifs->pbCur - 1;
    imageTag->low |= GIF_TAG_EOP;
}

/* Builds a permanent VIF packet that uploads a group's palettes and bitmaps and flushes the texture cache: its address, or 0 when
   the group is empty. */
extern "C" int PqwVifsBitmapUpload__Fi(ZPR *zpr, int group)
{
    GIFS gifs;
    int result = 0;
    VIFS vifs;
    UPLOADSCOPE frame;
    QW packetMemory[UPLOAD_PACKET_QUADWORDS];
    u32 packetQuadwords;
    QW *packet;
    int cursorStart = zpr->cur;
    CStackFrame_Construct(&frame);
    AllocateTempPacketBuffer(&vifs, (B_003DCF9C * 3 + g_cbmpUploadMax) * 10 + 4);
    AddDmaCnt__4DMAS(&vifs);
    WriteVifFlush(&vifs);
    for (int index = 0; index < g_cpalette; index++) {
        CLUT *palette = &g_apalette[index];
        if (palette->group == group) {
            Reset__4DMAS(&gifs);
            AllocStatic__4DMASiP2QW(&gifs, UPLOAD_PACKET_QUADWORDS, packetMemory);
            int block = AllocZpr(zpr, palette->iblock);
            BuildClutTex2__FP4CLUTi(palette, block);
            BuildClutGifs__FP4CLUTiP4GIFS(palette, block, &gifs);
            EndPacketAtLastTag(&gifs);
            DetachPacketBuffer(&gifs, &packetQuadwords, &packet);
            AddVifDirect__4VIFSiP2QWi(&vifs, packetQuadwords, packet, 0);
            WriteVifDirectRef(&vifs, palette->cb2, (QW *)palette->pqw2, 0);
        }
    }
    for (int index = 0; index < g_cbmp; index++) {
        BMP *bitmap = &g_abmp[index];
        if (group == bitmap->bmpk) {
            Reset__4DMAS(&gifs);
            AllocStatic__4DMASiP2QW(&gifs, UPLOAD_PACKET_QUADWORDS, packetMemory);
            int block = AllocZpr(zpr, bitmap->iblock);
            BuildBmpTex0__FP3BMPi(bitmap, block);
            BuildBmpGifs__FP3BMPiP4GIFS(bitmap, block, &gifs);
            EndPacketAtLastTag(&gifs);
            DetachPacketBuffer(&gifs, &packetQuadwords, &packet);
            AddVifDirect__4VIFSiP2QWi(&vifs, packetQuadwords, packet, 0);
            WriteVifDirectRef(&vifs, bitmap->cqw, (QW *)bitmap->pvPixels, 0);
        }
    }
    if (cursorStart < zpr->cur) {
        Reset__4DMAS(&gifs);
        AllocStatic__4DMASiP2QW(&gifs, UPLOAD_PACKET_QUADWORDS, packetMemory);
        AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
        PackAD__4GIFSll(&gifs, GS_TEXFLUSH, 0);
        EndGifPacket(&gifs);
        DetachPacketBuffer(&gifs, &packetQuadwords, &packet);
        AddVifDirect__4VIFSiP2QWi(&vifs, packetQuadwords, packet, 0);
        WriteVifFlush(&vifs);
        EndDmaCnt__4DMAS(&vifs);
        AddDmaRet__4DMAS(&vifs);
        DMAS_DetachCopyPermanent(&vifs, 0, 0, &result);
    }
    int packetAddress = result;
    CStackFrame_Destructor(&frame, 2);
    return packetAddress;
}
