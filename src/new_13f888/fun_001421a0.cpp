// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"

extern "C" {
void Carry_Attach(void *, s32);
void Carry_Detach(void *);
void SetJtAttach5(JT *, s32);

void func_001421A0(JT *pjt, s32 ptarget) {
    SetJtAttach5(pjt, 0);
    if (ptarget != 0) {
        Carry_Attach(pjt->PvAttachCarry(), ptarget);
        return;
    }
    Carry_Detach(pjt->PvAttachCarry());
}

}
