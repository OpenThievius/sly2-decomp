#include "types.h"
struct Gadget { u8 unknown_0x0[0x98]; float bounce; };
extern "C" void func_001F4FB0(void *, Gadget *);
extern "C" void AdjustGadgetObjNewXp(void *pso, Gadget *pxp)
{
    func_001F4FB0(pso, pxp);
    pxp->bounce = 0.25f;
}
