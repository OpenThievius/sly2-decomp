// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"

/* the GS's TEX0 register (TEX2 writes its psm and palette fields) */
struct TEX0 {
    u64 tbp0 : 14;
    u64 tbw : 6;
    u64 psm : 6;
    u64 tw : 4;
    u64 th : 4;
    u64 tcc : 1;
    u64 tfx : 2;
    u64 cbp : 14;
    u64 cpsm : 4;
    u64 csm : 1;
    u64 csa : 5;
    u64 cld : 3;
};

struct CLUT {
    u8 unknown_0x0[8];
    /* 0x08 */ u16 colorCount;
    u8 unknown_0xA[0xE];
    /* 0x18 */ TEX0 tex2;
};

/* GS pixel formats */
enum {
    GS_PSMCT32 = 0,
    GS_PSMT8 = 0x13,
    GS_PSMT4 = 0x14
};

/* The register that loads a palette placed at a block of GS memory: 4-bit indices for up to 16 colors, 8-bit above. */
void BuildClutTex2__FP4CLUTi(CLUT *palette, int block)
{
    palette->tex2.cbp = block;
    palette->tex2.psm = palette->colorCount <= 0x10 ? GS_PSMT4 : GS_PSMT8;
    palette->tex2.cpsm = GS_PSMCT32;
    palette->tex2.csm = 0;
    palette->tex2.csa = 0;
    palette->tex2.cld = 1;
}
