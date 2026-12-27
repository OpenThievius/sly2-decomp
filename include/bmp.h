/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BMP, a bitmap record of the font loader (src/font/LoadBitmap.cpp reads its first 0x18 bytes from the stream, LoadBuiltInFont hands it
   to BuildBmpTex0 and BuildBmpGifs) and CLUT, the palette beside it. Only the fields these two functions read are named; the others
   (size, format: src/gs/BuildBmp*) are gaps here. C++ only. */
#ifndef FONT_BMP_H
#define FONT_BMP_H
#include "types.h"
#include "gstex0.h"

struct BMP {
    /* 0x00 */ s32 oid;          /* LoadBitmap: the key of PidFindInIdTableA_1ed4e0 */
    /* 0x04 */ u8 bmpk;          /* 1: pixels are not stored in the stream; 0: not loaded */
    /* 0x05 */ s8 ccond;         /* LoadBitmap: the number of condition ids that follow */
    u8 unknown_0x6[2];
    /* 0x08 */ u16 width;        /* BuildBmpGifs, BuildBmpTex0 */
    /* 0x0A */ u16 height;       /* the same */
    /* 0x0C */ u8 pixelFormat;   /* BuildBmpGifs, BuildBmpTex0; 0 is 32 bits: FBuildUploadBitmapGifs: while it is 0 the ZPR cursor is padded to 0x20 before the allocation (one reader) */
    /* 0x0D */ u8 bufferWidth;   /* BuildBmpGifs, BuildBmpTex0: in 64 pixels */
    /* 0x0E */ u16 iblock;       /* LoadBuiltInFont: the size in GS blocks it asks AllocZpr for */
    /* 0x10 */ s32 cbPixels;     /* bytes of pixels */
    /* 0x14 */ void *pvPixels;   /* LoadBitmap allocates it; LoadBuiltInFont copies it into the font (pqwBmp2) */
    /* 0x18 */ s32 cqw;          /* quadwords of pixels, rounded up; LoadBuiltInFont copies it into the font (cbBmp2) */
    u8 unknown_0x1C[4];
    union {
        /* 0x20 */ s64 tex0;         /* BuildBmpTex0 builds it, LoadBuiltInFont copies it into the font */
        struct GSTEX0 tex0Fields; /* the register by its fields */
    };
};

struct CLUT {
    /* 0x00 */ s32 oid;          /* FBuildUploadBitmapGifs: the key of PidFindInIdTableB (AddToIdTableB adds the record; the BMP's oid is the same word) */
    /* 0x04 */ u8 group;         /* FBuildUploadBitmapGifs, PqwVifsBitmapUpload: the upload group it is built with (BMP::bmpk's place) */
    u8 unknown_0x5[3];
    /* 0x08 */ u16 colorCount;   /* BuildClutGifs, BuildClutTex2 */
    /* 0x0A */ u16 iblock;
    /* 0x0C */ void *pqw2;
    /* 0x10 */ s32 cb2;
    u8 unknown_0x14[4];
    union {
        /* 0x18 */ s64 tex2;
        struct GSTEX0 tex2Fields; /* BuildClutTex2 sets the register by its fields */
    };
};

#ifdef __cplusplus
/* Functions that several sources call. */
struct GIFS;

extern "C" {
void BuildBmpGifs__FP3BMPiP4GIFS(BMP *bitmap, int block, GIFS *gifs);
void BuildBmpTex0__FP3BMPi(BMP *bitmap, int block);
}
#endif

#endif
