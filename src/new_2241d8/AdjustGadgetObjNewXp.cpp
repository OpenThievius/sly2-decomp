#include "types.h"
struct Gadget { u8 unknown_0x0[0x98]; float bounce; };
extern "C" void AdjustSoNewXp(void *, Gadget *, int);
extern "C" void AdjustGadgetObjNewXp(void *pso, Gadget *pxp, int iside)
{
    AdjustSoNewXp(pso, pxp, iside);
    pxp->bounce = 0.25f;
}
