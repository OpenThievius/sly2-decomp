// SPDX-License-Identifier: GPL-3.0-or-later
#include "script.h"
extern "C" {
void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
void AddScriptRun(SCRIPT *script, int oid, int field_0x8, int field_0xC) {
    PCMDRUN *command = (PCMDRUN *)PcmdAllocScript(script, PCMDK_Run, oid);
    command->field_0x8 = field_0x8;
    command->field_0xC = field_0xC;
}
}
