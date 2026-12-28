// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bmp.h"
#include "gifs.h"
#include "zpr.h"
#include "shd_api.h"

/* GS pixel formats */
enum {
    GS_PSMCT32 = 0
};
#define PSMCT32_BLOCK_ALIGNMENT 0x20 /* a 32-bit bitmap starts on a boundary of this many blocks */

extern "C" {
struct DMAS;
void AddDmaRefs__4DMASiP2QW(DMAS *dmas, int quadwordCount, QW *data);
void AddToIdTableA_1ed470(s32 *entry);
void AddToIdTableB_1ed560(s32 *entry);
int AllocZpr(ZPR *, int);
void BuildClutTex2__FP4CLUTi(CLUT *, int);
BMP *PidFindInIdTableA_1ed4e0(int);
CLUT *PidFindInIdTableB_1ed5d0(int);
extern int g_cbmp;      /* the bitmaps' count */
extern BMP *g_abmp;
extern int g_cpalette;      /* the palettes' count */
extern CLUT *g_apalette;
}
/* Places a group's palettes and bitmaps in GS memory (one that another record loaded already shares its place) and sets their texture
   registers; with a packet, adds the uploads of those that fit under the limit. Gives whether the packet grew. */
extern "C" int FBuildUploadBitmapGifs__FiP3GSBP4GIFS(int group, ZPR *zpr, GIFS *gifs)
{
    u8 *cursorStart = gifs != 0 ? gifs->pbCur : 0;
    for (int i = 0; i < g_cpalette; i++) {
        CLUT *palette = &g_apalette[i];
        if (group == palette->group) {
            CLUT *loaded = PidFindInIdTableB_1ed5d0(palette->oid);
            if (loaded != 0) {
                palette->tex2 = loaded->tex2;
            } else {
                int block = AllocZpr(zpr, palette->iblock);
                BuildClutTex2__FP4CLUTi(palette, block);
                if (gifs != 0 && zpr->cur <= (s32)(sptr)zpr->field_0x8) {
                    BuildClutGifs__FP4CLUTiP4GIFS(palette, block, gifs);
                    AddDmaRefs__4DMASiP2QW(gifs, palette->cb2, (QW *)palette->pqw2);
                }
                AddToIdTableB_1ed560(&palette->oid);
            }
        }
    }
    for (int i = 0; i < g_cbmp; i++) {
        BMP *bitmap = &g_abmp[i];
        if (group == bitmap->bmpk) {
            BMP *loaded = PidFindInIdTableA_1ed4e0(bitmap->oid);
            if (loaded != 0) {
                bitmap->tex0 = loaded->tex0;
            } else {
                if (bitmap->pixelFormat == GS_PSMCT32) {
                    int misaligned = zpr->cur & (PSMCT32_BLOCK_ALIGNMENT - 1);
                    if (misaligned != 0)
                        AllocZpr(zpr, PSMCT32_BLOCK_ALIGNMENT - misaligned);
                }
                int block = AllocZpr(zpr, bitmap->iblock);
                BuildBmpTex0__FP3BMPi(bitmap, block);
                if (gifs != 0 && zpr->cur <= (s32)(sptr)zpr->field_0x8) {
                    BuildBmpGifs__FP3BMPiP4GIFS(bitmap, block, gifs);
                    AddDmaRefs__4DMASiP2QW(gifs, bitmap->cqw, (QW *)bitmap->pvPixels);
                }
                AddToIdTableA_1ed470(&bitmap->oid);
            }
        }
    }
    if (gifs == 0)
        return 0;
    return gifs->pbCur != cursorStart;
}
