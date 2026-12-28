#include "runblend.h"
extern "C" void InitRunBlend(RUNBLEND *prunblend, ALO *palo, int sfx)
{
    prunblend->palo = palo;
    prunblend->sfx = sfx;
    prunblend->uVolumeFast = 1.0f;
    prunblend->uVolumeSlow = 0.6f;
}
