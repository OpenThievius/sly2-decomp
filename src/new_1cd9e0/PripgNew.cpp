#include "sly2.h"
#include "sw.h"
#include "factory.h"
#include "rip.h"
extern "C" char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
void *memset(void *, int, unsigned int);
struct SL;
extern "C" SL *PdlFromSwCid(SW *psw, s32 cid);
struct SL;
extern "C" void AppendSlEntry(SL *psl, void *pv);
extern char D_002D9978[];
extern char D_002D77D8[];

RIPG *PripgNew(SW *sw, int kind)
{
    if (kind == 0 && sw->pripgCached != 0)
        return (RIPG *)sw->pripgCached;
    RIPG *pripg = (RIPG *)PvAllocSlotheapImpl(&sw->slotheapRipg);
    if (pripg == 0)
        return 0;
    memset(pripg, 0, sizeof(RIPG));
    NEWSO *pnew = (NEWSO *)pripg;
    pnew->basic.field_0x0 = 0;
    pnew->basic.psidebag = 0;
    pnew->basic.pvtbl = D_002D9978;
    __7GLOBSET(&pnew->globset);
    pripg->kind = kind;
    pnew->basic.pvtbl = D_002D77D8;
    AppendSlEntry(PdlFromSwCid(sw, 0x57), pripg);
    pripg->Init();
    pripg->AddHierarchy();
    pripg->PostLoad();
    if (kind == 0)
        sw->pripgCached = (struct PRIPG *)pripg;
    return pripg;
}
