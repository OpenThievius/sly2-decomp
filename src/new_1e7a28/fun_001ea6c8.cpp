#include "shd.h"
#include "types.h"
/* a palette record's and a bitmap record's parts of the GS's TEX0 register */
struct CLUTTEX0 { u8 unknown_0x0[0x18]; u64 tex0; };
struct BMPTEX0 { u8 unknown_0x0[0x20]; u64 tex0; };
extern "C" int func_001EA688(const SHD *);
/* the TEX0 value of one frame and palette of a texture */
extern "C" u64 func_001EA6C8(TEX *ptex, int iframe, int ipalette)
{
    u64 tex0 = ((BMPTEX0 **)ptex->abmp)[iframe]->tex0;
    CLUTTEX0 *pclut = ((CLUTTEX0 **)ptex->apal)[iframe * func_001EA688(ptex->owner) + ipalette];
    if (pclut)
        tex0 |= pclut->tex0;
    return tex0;
}
