/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "script.h"
#include "slotheaps.h"
extern SW g_sw;
extern "C" {
struct SLOTHEAP;

void AppendSlEntry(SL *psl, void *pv);

void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid) {
    struct PCMD *command = (struct PCMD *)PvAllocSlotheapImpl(&g_sw.slotheapPcmd);
    command->type = type;
    command->oid = oid;
    AppendSlEntry(&script->slPcmd, command);
    return command;
}
}
