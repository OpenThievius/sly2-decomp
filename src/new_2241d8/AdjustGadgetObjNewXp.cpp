#include "types.h"
struct Gadget { u8 unknown_0x0[0x98]; float bounce; };
extern "C" void AdjustSoNewXp(void *, Gadget *);
extern "C" void AdjustGadgetObjNewXp(void *pso, Gadget *pxp)
{
    AdjustSoNewXp(pso, pxp);
    pxp->bounce = 0.25f;
}
