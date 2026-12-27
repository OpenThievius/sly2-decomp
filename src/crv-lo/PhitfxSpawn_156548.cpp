#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "hitfx.h"
#include "basicvptr.h"
extern "C" SW B_003DD490;
extern "C" char D_002CE2B8;
#include "basichold.h"
extern "C" char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
struct DL;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
struct CFrame;
extern "C" void CFramePtr_Assign(struct CFrame **pptr, struct CFrame *frame);
extern "C" void PhitfxSpawn_156548(HITFXDEF *pdef, QW pos, LO *ploTarget, HITFX **pphitfx)
{
    HITFX *phitfx = (HITFX *)PvAllocSlotheapImpl(&B_003DD490.slotheapHitfx);
    memset(phitfx, 0, sizeof(HITFX));
    ((BASICVPTR *)phitfx)->vtable = &D_002CE2B8;
    phitfx->pframe = 0;
    phitfx->psidebag = 0;
    phitfx->pdef = pdef;
    phitfx->pos = pos;
    phitfx->targetPos = pos;
    phitfx->ploTarget = ploTarget;
    phitfx->id = ++B_003DD490.idHitfxLast;
    phitfx->tStart = g_2dded0.t;
    phitfx->level = pdef->field_0x64;
    AppendDlEntry(&B_003DD490.dlHitfx, phitfx);
    phitfx->OnAdd();
    BASICHOLD hold(phitfx);
    CFramePtr_Assign(&phitfx->pframe, pdef->pframe);
    if (pphitfx) *pphitfx = phitfx;
    phitfx->HandleSpliceEvent(2, 0, 0, 0, 0);
}
