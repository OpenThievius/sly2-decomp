// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "xffilter.h"
extern "C" {
void SetMurrayState(MURRAY *, s32);
struct XFFILTER;
void DemoteAsegaXfActs(ASEGA *pasega, ALO *palo, int cfilter, XFFILTER *afilter);
extern XFFILTER D_002C09F8[5];

void EndMurrayAttack(MURRAY *pmurray) {
    DemoteAsegaXfActs((ASEGA *)pmurray->field_0x1030, (ALO *)pmurray, 5, D_002C09F8);
    ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
    pmurray->field_0x1030 = 0;
    pmurray->field_0x190C = pasega;
    SetMurrayState(pmurray, MURRAYS_Stand);
}

}
