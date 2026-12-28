#include "sohit.h"
#include "xp.h"
extern "C" void AdjustSoNewXp(SOHIT *, XP *);
extern "C" void func_0017F1A0(SOHIT *psohit, XP *pxp)
{
    AdjustSoNewXp(psohit, pxp);
    pxp->friction = 0.0f;
    pxp->bounce = 0.0f;
}
