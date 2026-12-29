#include "sly2.h"
#include "hitfx.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
#include "basichold.h"
extern "C" s32 FHitFxGone(void *pfx);
struct DL;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
#ifdef __mips__
extern char g_sw_dlHitfx;
#else
#define g_sw_dlHitfx (*(char *)&g_sw.dlHitfx)
#endif
extern "C" void HitFx_Remove(HITFX *phitfx)
{
    if (FHitFxGone(phitfx) == 0) {
        BASICHOLD hold(phitfx);
        phitfx->PostMessage(0xF, phitfx);
        if (FHitFxGone(phitfx) != 0) {
            return;
        }
        RemoveDlEntry((DL *)&g_sw_dlHitfx, phitfx);
        phitfx->HandleSpliceEvent(3, 0, 0, 0, 0);
        phitfx->Slot2();
    }
}
