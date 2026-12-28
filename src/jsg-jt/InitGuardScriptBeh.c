/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardscriptbeh.h"
struct GOAL;

void AddGuardSgs(struct STEPGUARD *pguard, s32 sgs);
void Goal_Init(struct GOAL *pgoal);

void InitGuardScriptBeh(struct GUARDSCRIPTBEH *beh) {
    Goal_Init((struct GOAL *)beh);
    AddGuardSgs(beh->pguard, 0x21);
}
