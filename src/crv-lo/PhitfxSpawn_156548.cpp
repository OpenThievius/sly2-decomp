#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "hitfx.h"
#include "basicvptr.h"
extern "C" SW B_003DD490;
extern "C" char D_002CE2B8;
extern "C" void *PvAllocSlotheapImpl(void *);
extern "C" void AppendDlEntry(void *, void *);
extern "C" void CFramePtr_Assign(void *, CFrame *);
struct HOLD {
    HITFX *fx;
    HOLD(HITFX *target) { fx = target; fx->OnAdd(); }
    ~HOLD() { fx->Slot2(); }
};
extern "C" void PhitfxSpawn_156548(HITFXDEF *pdef, QW pos, LO *ploTarget, HITFX **out)
{
    HITFX *fx = (HITFX *)PvAllocSlotheapImpl(&B_003DD490.slotheapHitfx);
    memset(fx, 0, 0x60);
    ((BASICVPTR *)fx)->vtable = &D_002CE2B8;
    fx->pframe = 0;
    fx->psidebag = 0;
    fx->pdef = pdef;
    fx->pos = pos;
    fx->targetPos = pos;
    fx->ploTarget = ploTarget;
    int id = B_003DD490.idHitfxLast + 1;
    B_003DD490.idHitfxLast = id;
    fx->id = id;
    fx->tStart = g_2dded0.t;
    fx->level = pdef->field_0x64;
    AppendDlEntry(&B_003DD490.dlHitfx, fx);
    fx->OnAdd();
    HOLD hold(fx);
    CFramePtr_Assign(fx, pdef->pframe);
    if (out) *out = fx;
    fx->HandleSpliceEvent(2, 0, 0, 0, 0);
}
