/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardscriptbeh.h"

void AddGuardSgs(struct STEPGUARD *pguard, s32 sgs);
void Goal_Init(struct GUARDSCRIPTBEH *beh);

void InitGuardScriptBeh(struct GUARDSCRIPTBEH *beh) {
    Goal_Init(beh);
    AddGuardSgs(beh->pguard, 0x21);
}
