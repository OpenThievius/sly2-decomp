#include "types.h"
#include "rip.h"
#include "sw.h"
void AddRipRef(RIP *);
extern "C" {
RIPG *PripgNew(void *, int);
void *PvAllocSlotheapImpl(void *);
RIP *ConstructRipOfType(void *, int);
void AppendDlEntry(void *, void *);
extern char B_003DD490[];
}

RIP *PripNewRipg(SW *psw, int ript, RIPG *pripg)
{
    if (pripg == 0) {
        pripg = PripgNew(B_003DD490, 0);
        if (pripg == 0)
            return 0;
    }
    void *pvSlot = PvAllocSlotheapImpl(&psw->slotheapRip);
    if (pvSlot != 0) {
        RIP *prip = ConstructRipOfType(pvSlot, ript);
        prip->pripg = pripg;
        AppendDlEntry(&pripg->rips, prip);
        AddRipRef(prip);
        return prip;
    }
    return 0;
}
