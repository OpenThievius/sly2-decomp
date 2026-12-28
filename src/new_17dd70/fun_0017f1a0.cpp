#include "sohit.h"
#include "xp.h"
extern "C" void AdjustSoNewXp(struct SO *pso, struct XP *pxp, int ixpd);
extern "C" void func_0017F1A0(SOHIT *psohit, XP *pxp, int iside)
{
    AdjustSoNewXp(psohit, pxp, iside);
    pxp->friction = 0.0f;
    pxp->bounce = 0.0f;
}
