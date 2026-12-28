#include "sly2.h"
#include "hitfx.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
#include "basichold.h"
extern "C" s32 FHitFxGone(void *pfx);
struct DL;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
#ifdef __mips__
extern char B_003E148C;
#else
#define B_003E148C (*(char *)&B_003DD490.dlHitfx)
#endif
extern "C" void HitFx_Remove(HITFX *phitfx)
{
    if (FHitFxGone(phitfx) == 0) {
        BASICHOLD hold(phitfx);
        phitfx->PostMessage(0xF, phitfx);
        if (FHitFxGone(phitfx) != 0) {
            return;
        }
        RemoveDlEntry((DL *)&B_003E148C, phitfx);
        phitfx->HandleSpliceEvent(3, 0, 0, 0, 0);
        phitfx->Slot2();
    }
}
