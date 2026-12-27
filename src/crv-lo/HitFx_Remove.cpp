#include "sly2.h"
#include "hitfx.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
/* releases the hit effect when it goes out of scope */
struct REFHITFX {
    HITFX *phitfx;
    REFHITFX(HITFX *phitfxHeld) { phitfx = phitfxHeld; }
    ~REFHITFX() { phitfx->Slot2(); }
};
extern "C" int FHitFxGone(HITFX *);
extern "C" void RemoveDlEntry(void *, HITFX *);
#ifdef __mips__
extern char B_003E148C;
#else
#define B_003E148C (*(char *)&B_003DD490.dlHitfx)
#endif
extern "C" void HitFx_Remove(HITFX *phitfx)
{
    if (FHitFxGone(phitfx) == 0) {
        REFHITFX ref(phitfx);
        phitfx->OnAdd();
        phitfx->PostMessage(0xF, phitfx);
        if (FHitFxGone(phitfx) != 0) {
            return;
        }
        RemoveDlEntry(&B_003E148C, phitfx);
        phitfx->HandleSpliceEvent(3, 0, 0, 0, 0);
        phitfx->Slot2();
    }
}
