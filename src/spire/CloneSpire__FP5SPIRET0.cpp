#include "spire.h"
extern "C" void CloneXfm(SPIRE *, SPIRE *);
/* Clones the source's XFM into the new spire, which keeps its own link in the spire list. */
extern "C" void CloneSpire__FP5SPIRET0(SPIRE *pspireNew, SPIRE *pspireSrc)
{
    DLE dle = pspireNew->dle;
    CloneXfm(pspireNew, pspireSrc);
    pspireNew->dle = dle;
}
