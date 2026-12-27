/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardscriptbeh.h"

void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void SetGuardScript(struct GUARDSCRIPTBEH *beh, struct SCRIPT *script, int flag, struct SCRIPTRESUME *resume);
void func_001EF038(struct GOAL *goal);

void ExitGuardScriptBeh(struct GUARDSCRIPTBEH *beh) {
    Goal_Deactivate(beh);
    func_001EF038(beh);
    SetGuardScript(beh, 0, 0, 0);
    RemoveGuardSgs(beh->pguard, 0x21);
}
