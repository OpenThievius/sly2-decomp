// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bmp.h"

/* GS pixel formats */
enum {
    GS_PSMCT32 = 0,
    GS_PSMT8 = 0x13,
    GS_PSMT4 = 0x14
};

/* The register that loads a palette placed at a block of GS memory: 4-bit indices for up to 16 colors, 8-bit above. */
void BuildClutTex2__FP4CLUTi(CLUT *palette, int block)
{
    palette->tex2Fields.cbp = block;
    palette->tex2Fields.psm = palette->colorCount <= 0x10 ? GS_PSMT4 : GS_PSMT8;
    palette->tex2Fields.cpsm = GS_PSMCT32;
    palette->tex2Fields.csm = 0;
    palette->tex2Fields.csa = 0;
    palette->tex2Fields.cld = 1;
}
