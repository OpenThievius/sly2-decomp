/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Records used while loading a glob and its indexed geometry. */
#ifndef SLY2_GLOB_H
#define SLY2_GLOB_H
#include "lo.h"

struct GLOBREC {
    /* 0x00 */ char c0;
    /* 0x01 */ s8 cweight;
    /* 0x02 */ s8 grf;         /* CloneGlobset: bit 0 set when the glob owns its DMA chain */
    /* 0x03 */ char type;
    /* 0x04 */ f32 f4;
    /* 0x08 */ s32 field_0x8;  /* CloneGlobset: not 0 when the clone needs a DMA chain of its own */
    /* 0x0C */ s32 base;
    /* 0x10 */ u32 dma;
};

struct GLOBWEIGHT {
    /* 0x00 */ s32 oid;              /* the object the bone follows, read from the stream */
    /* 0x04 */ s32 pso;              /* BindGlobset: that object */
    /* 0x08 */ s32 ref;              /* what its PxfFromRef takes for the transform */
    /* 0x0C */ struct XF *pxf; /* UploadGlobPoseMatrices: the transform the bone follows */
    /* 0x10 */ QW bind[4];     /* the same: the bind matrix */
};

struct GLOBINFO {
    /* 0x00 */ int n0;
    /* 0x04 */ void *pxf;
    u8 unknown_0x8[4];
    unsigned type : 3;
    unsigned c : 5;
    unsigned pad8b : 2;
    unsigned fHasF : 1;
    unsigned fFlag : 1;
    /* 0x10 */ u32 dma;
    /* 0x14 */ s32 field_0x14;
    /* 0x18 */ GLOBWEIGHT *aweight;
    u8 unknown_0x1C[0xC];
};

/* the flags of the unpack descriptor that starts each batch: LoadGlobIndexedFromBrx and LoadGlobFromBrx assign it whole, `flags = (UNPACKFLAGS){1}`,
   and then or bits into `grf` (docs/contributing/exceptions.md) */
union UNPACKFLAGS {
    u16 grf;
    struct {
        u16 fFirst : 1;
        u16 fSecond : 1;
        u16 unknown_2 : 1;
        u16 fOnly : 1;      /* LoadGlobIndexedFromBrx: the geometry has one pass */
        u16 unknown_4 : 12;
    } bits;
};

struct GLOBLOADINFO {
    f32 sFog;      /* BuildCmFgfn's argument */
    s32 cqwBatch;  /* LoadGlobFromBrx: the size of the batch chain it builds */
    s32 mode;      /* 0 to 2: a flag of the first unpack descriptor (0x100, 0x200, 0x400) */
};

#if defined(__mips__)
SLY2_SIZE_CHECK(GLOBREC, 0x14);
SLY2_OFFSET_CHECK(GLOBREC, base, 0xC);
SLY2_OFFSET_CHECK(GLOBREC, dma, 0x10);
SLY2_SIZE_CHECK(GLOBWEIGHT, 0x50);
SLY2_SIZE_CHECK(GLOBINFO, 0x28);
SLY2_OFFSET_CHECK(GLOBINFO, dma, 0x10);
SLY2_OFFSET_CHECK(GLOBINFO, aweight, 0x18);
#endif
#endif
