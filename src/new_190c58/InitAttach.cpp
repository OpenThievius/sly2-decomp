// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
extern "C" {
void Carry_Init(u8 *pcarry);
struct RUNBLEND;
void func_0020B840(RUNBLEND *prunblend, ALO *palo, int sfx);
void InitAttach(ATTACH *pattach, SLY *pjt) {
    pattach->pjt = pjt;
    pattach->kind = -1;
    pattach->field_0x0C = -1;
    pattach->field_0x4FC = -1;
    func_0020B840((RUNBLEND *)pattach->runA, (ALO *)pjt, 0x6F);
    func_0020B840((RUNBLEND *)pattach->runB, (ALO *)pjt, 0x6F);
    Carry_Init(pattach->carry);
}
}
