/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"
struct JTPIPE;
struct JMP;
struct CRVFOLLOW;

extern "C" {
void HoldJtOnAttach(CRVFOLLOW *pattach);
void SnapJmpToLedge(JMP *pjmp);
void SnapJtToPipe(JTPIPE *ppipe);
void func_001F4FA8(JT *pjt);

void func_00140D00(JT *pjt) {
    func_001F4FA8(pjt);
    if (pjt->jmpState != -1) {
        SnapJmpToLedge((JMP *)pjt->PvJmp());
    }
    if (pjt->field_0x4CC != -1) {
        HoldJtOnAttach((CRVFOLLOW *)pjt->PvAttach());
    }
    if (pjt->field_0xF54 != -1) {
        SnapJtToPipe((JTPIPE *)pjt->PvPipe());
    }
}
}
