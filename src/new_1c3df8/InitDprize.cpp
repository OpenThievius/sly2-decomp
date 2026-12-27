// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "sw.h"
extern float D_002A7710;
struct SO;
extern "C" void InitSo(SO *so);
struct SO;
extern "C" void SetAloInteract(SO *alo, unsigned mask, unsigned value);
extern "C" void InitDprize(DPRIZE *dprize)
{
    InitSo(dprize);
    SetAloInteract(dprize, 0x17E, 8);
    dprize->collectable = 1;
    dprize->field_0x21C = 30.0f;
    dprize->dprizes = DPRIZES_NONE;
    dprize->dprizesInitial = DPRIZES_IDLE;
    dprize->smaGoal = -1;
    dprize->aoidploGlint[0].oid = -1;
    dprize->aoidploGlint[1].oid = -1;
    dprize->aoidploGlint[2].oid = -1;
    dprize->aoidploB[0].oid = -1;
    dprize->aoidploB[1].oid = -1;
    dprize->aoidploB[2].oid = -1;
    dprize->tExpire = D_002A7710;
    dprize->field_0x224 = -1;
    if (!(dprize->grfSw & 1))
        dprize->pgrfentry->grf |= 2;
    else
        dprize->grfSw |= 2;
}
