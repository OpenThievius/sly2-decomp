#include "runblend.h"
extern "C" void func_0020B840(RUNBLEND *prunblend, ALO *palo, int sfx)
{
    prunblend->palo = palo;
    prunblend->sfx = sfx;
    prunblend->uVolumeFast = 1.0f;
    prunblend->uVolumeSlow = 0.6f;
}
