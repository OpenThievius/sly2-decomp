/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

void SetJmpState(struct JMP *pjmp, s32 kind, s32 param, void *pvBody);
struct JT;
void SpendJtGadgetPower(struct JT *jt, int gadget);
struct ATTACH;
void StartAttach(struct ATTACH *pattach, unsigned kind, struct LO *ptarget, s32 imember);

void func_00141D38(struct JTVIEW *pjt, s32 gadget) {
    switch (gadget) {
    case 14:
    case 21:
    case 23:
        pjt->field_0x9BC = gadget;
        StartAttach((struct ATTACH *)pjt->attach, 0xB, 0, 0);
        return;
    case 12:
        SpendJtGadgetPower((struct JT *)pjt, 0xC);
        SetJmpState((struct JMP *)pjt->jmp, 0x11, 0, 0);
        return;
    }
}
