#include "shd.h"
#include "types.h"
#include "gifs.h"
void *memset(void *, int, unsigned int);
extern "C" u64 GsTex0OfTex(TEX *ptex, int iframe, int ipalette);
extern "C" void PackAD__4GIFSll(GIFS *, s64, s64);
struct TEX1 { u64 lcm : 1; u64 unknown_bits1 : 4; u64 mmag : 1; u64 mmin : 3; };
struct CLAMP { u64 wms : 2; u64 wmt : 2; };
extern "C" void PackTexGsRegisters(TEX *ptex, int ipalette, GIFS *pgifs)
{
    TEX1 tex1;
    CLAMP clamp;
    SHD *pshd = ptex->owner;
    for (int iframe = pshd->cframe - 1; iframe >= 0; iframe--)
        PackAD__4GIFSll(pgifs, 6, GsTex0OfTex(ptex, iframe, ipalette));
    memset(&tex1, 0, sizeof(tex1));
    tex1.lcm = 1;
    if (ipalette == 2) {
        tex1.mmag = 0;
        tex1.mmin = 0;
    } else {
        tex1.mmag = 1;
        tex1.mmin = 1;
    }
    PackAD__4GIFSll(pgifs, 0x14, *(s64 *)&tex1);
    memset(&clamp, 0, sizeof(clamp));
    if (ptex->flags & 1)
        clamp.wms = 1;
    if (ptex->flags & 2)
        clamp.wmt = 1;
    PackAD__4GIFSll(pgifs, 8, *(s64 *)&clamp);
}
