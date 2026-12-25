// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bmp.h"
#include "gifs.h"
/* the GSB, the ZPR (zpr.h) as far as the upload reads it: its next free block, and the word it is compared with */
struct GSB { u8 unknown_0x0[4]; int cursor; int limit; };
extern "C" {
void AddDmaRefs__4DMASiP2QW(GIFS *, int, QW *);
void AddToIdTableA_1ed470(BMP *);
void AddToIdTableB_1ed560(CLUT *);
int AllocZpr(GSB *, int);
void BuildBmpGifs__FP3BMPiP4GIFS(BMP *, int, GIFS *);
void BuildBmpTex0__FP3BMPi(BMP *, int);
void BuildClutGifs__FP4CLUTiP4GIFS(CLUT *, int, GIFS *);
void BuildClutTex2__FP4CLUTi(CLUT *, int);
BMP *PidFindInIdTableA_1ed4e0(int);
CLUT *PidFindInIdTableB_1ed5d0(int);
extern int B_003DCFF0;      /* the bitmaps' count */
extern BMP *B_003DCFF4;
extern int B_003DCFF8;      /* the palettes' count */
extern CLUT *B_003DCFFC;
}
/* Places a group's palettes and bitmaps in GS memory (one that another record loaded already shares its place) and sets their texture
   registers; with a packet, adds the uploads of those that fit under the limit. Gives whether the packet grew. */
extern "C" int FBuildUploadBitmapGifs__FiP3GSBP4GIFS(int group, GSB *gsb, GIFS *gifs)
{
    u8 *cursorStart;
    if (gifs != 0) {
        cursorStart = gifs->pbCur;
    } else {
        cursorStart = 0;
    }
    for (int i = 0; i < B_003DCFF8; i++) {
        CLUT *palette = &B_003DCFFC[i];
        if (group == palette->group) {
            CLUT *loaded = PidFindInIdTableB_1ed5d0(palette->oid);
            if (loaded != 0) {
                palette->tex2 = loaded->tex2;
            } else {
                int block = AllocZpr(gsb, palette->iblock);
                BuildClutTex2__FP4CLUTi(palette, block);
                if (gifs != 0 && gsb->cursor <= gsb->limit) {
                    BuildClutGifs__FP4CLUTiP4GIFS(palette, block, gifs);
                    AddDmaRefs__4DMASiP2QW(gifs, palette->cb2, (QW *)palette->pqw2);
                }
                AddToIdTableB_1ed560(palette);
            }
        }
    }
    for (int i = 0; i < B_003DCFF0; i++) {
        BMP *bitmap = &B_003DCFF4[i];
        if (group == bitmap->bmpk) {
            BMP *loaded = PidFindInIdTableA_1ed4e0(bitmap->oid);
            if (loaded != 0) {
                bitmap->tex0 = loaded->tex0;
            } else {
                if (bitmap->field_0xC == 0) { /* 32-bit pixels start on a 32-block boundary */
                    int misaligned = gsb->cursor & 0x1F;
                    if (misaligned != 0)
                        AllocZpr(gsb, 0x20 - misaligned);
                }
                int block = AllocZpr(gsb, bitmap->iblock);
                BuildBmpTex0__FP3BMPi(bitmap, block);
                if (gifs != 0 && gsb->cursor <= gsb->limit) {
                    BuildBmpGifs__FP3BMPiP4GIFS(bitmap, block, gifs);
                    AddDmaRefs__4DMASiP2QW(gifs, bitmap->cqw, (QW *)bitmap->pvPixels);
                }
                AddToIdTableA_1ed470(bitmap);
            }
        }
    }
    if (gifs == 0)
        return 0;
    return gifs->pbCur != cursorStart;
}
