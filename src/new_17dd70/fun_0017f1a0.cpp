#include "sohit.h"
#include "xp.h"
extern "C" void func_001F4FB0(SOHIT *, XP *);
extern "C" void func_0017F1A0(SOHIT *psohit, XP *pxp)
{
    func_001F4FB0(psohit, pxp);
    pxp->friction = 0.0f;
    pxp->bounce = 0.0f;
}
