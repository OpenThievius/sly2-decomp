/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardscriptbeh.h"

struct GOAL;
struct GUARDSCRIPTBEH;
struct SCRIPT;
struct SCRIPTRESUME;
struct STEPGUARD;
struct GOAL;
void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void SetGuardScript(struct GUARDSCRIPTBEH *beh, struct SCRIPT *script, int flag, struct SCRIPTRESUME *resume);
void Goal_MarkInactive(struct GOAL *goal);

void ExitGuardScriptBeh(struct GUARDSCRIPTBEH *beh) {
    Goal_Deactivate(beh);
    Goal_MarkInactive(beh);
    SetGuardScript(beh, 0, 0, 0);
    RemoveGuardSgs(beh->pguard, 0x21);
}
