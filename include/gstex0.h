/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GSTEX0, the GS's TEX0 register by its fields (GS User's Manual names, in lower case): BuildBmpTex0 and func_001BE398 set a texture's part,
   BuildClutTex2 the palette's (TEX2 writes the same psm and palette fields). C and C++. */
#ifndef SLY2_GSTEX0_H
#define SLY2_GSTEX0_H
#include "types.h"

struct GSTEX0 {
    u64 tbp0 : 14; /* the texture's base block */
    u64 tbw : 6;   /* its width in 64 pixels */
    u64 psm : 6;   /* its pixel format */
    u64 tw : 4;    /* log2 of its width */
    u64 th : 4;    /* log2 of its height */
    u64 tcc : 1;   /* 1: its alpha is used */
    u64 tfx : 2;
    u64 cbp : 14;  /* the palette's base block */
    u64 cpsm : 4;
    u64 csm : 1;
    u64 csa : 5;
    u64 cld : 3;
};
#endif
