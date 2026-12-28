// SPDX-License-Identifier: GPL-3.0-or-later
#include "script.h"
extern "C" {
void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);

void AddScriptGoto(f32 field_0x14, SCRIPT *pscript, int oid, int field_0x10) {
    PCMDGOTO *pcmd = (PCMDGOTO *)PcmdAllocScript(pscript, PCMDK_Goto, oid);
    pcmd->field_0x14 = field_0x14;
    pcmd->field_0x10 = field_0x10;
}
}
