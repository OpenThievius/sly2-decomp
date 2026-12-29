#include "sly2.h"
#include "alloc.h"
#include "coin.h"
#include "stackframe.h"
extern "C" void *AllocateBackMemory(ALLOCREQ *);
extern "C" void LoadDprizeFromBrx(struct SO *pso, struct BIS *pbis);
extern "C" void ClearCoinLootDef(struct COIN *coin);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern "C" void LoadCoinFromBrx(COIN *coin, struct BIS *bis)
{
    char frame[0x10];
    CStackFrame_Construct(frame);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    preq->cb = COIN_LOOT_MAX * sizeof(COINLOOTDEF);
    preq->cbAlign = 0x10;
    coin->aloot = (COINLOOTDEF *)AllocateBackMemory(preq);
    LoadDprizeFromBrx(coin, bis);
    ClearCoinLootDef(coin);
    preq->cb = coin->cloot * sizeof(COINLOOTDEF);
    preq->cbAlign = 0x10;
    coin->aloot = (COINLOOTDEF *)PvAllocSwCopyImpl__FiPv(preq, coin->aloot);
    CStackFrame_Destructor(frame, 2);
}
