#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "hitfx.h"
#include "basicvptr.h"
#include "slotheaps.h"
extern "C" SW g_sw;
extern "C" char g_vtableHitFx;
#include "basichold.h"
struct DL;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
struct CFrame;
extern "C" void CFramePtr_Assign(struct CFrame **pptr, struct CFrame *frame);
extern "C" void PhitfxSpawn_156548(HITFXDEF *pdef, QW pos, LO *ploTarget, HITFX **pphitfx)
{
    HITFX *phitfx = (HITFX *)PvAllocSlotheapImpl(&g_sw.slotheapHitfx);
    memset(phitfx, 0, sizeof(HITFX));
    ((BASICVPTR *)phitfx)->vtable = &g_vtableHitFx;
    phitfx->pframe = 0;
    phitfx->psidebag = 0;
    phitfx->pdef = pdef;
    phitfx->pos = pos;
    phitfx->targetPos = pos;
    phitfx->ploTarget = ploTarget;
    phitfx->id = ++g_sw.idHitfxLast;
    phitfx->tStart = g_2dded0.t;
    phitfx->level = pdef->field_0x64;
    AppendDlEntry(&g_sw.dlHitfx, phitfx);
    phitfx->OnAdd();
    BASICHOLD hold(phitfx);
    CFramePtr_Assign(&phitfx->pframe, pdef->pframe);
    if (pphitfx) *pphitfx = phitfx;
    phitfx->HandleSpliceEvent(2, 0, 0, 0, 0);
}
