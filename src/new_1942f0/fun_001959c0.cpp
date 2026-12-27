// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "jmp.h"
extern "C" {
void EnsureAsegBlendDynamic(JT *, s32, s32, void *, s32, s32, s32, void *);

void func_001959C0(JMP *pjmp) {
    EnsureAsegBlendDynamic(pjmp->pjt, 0xC, 5, (u8 *)&pjmp->uIdle, 0, 0, 0, &pjmp->pasegblGlide);
}
}
