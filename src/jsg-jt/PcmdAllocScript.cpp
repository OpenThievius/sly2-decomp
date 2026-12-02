/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "script.h"
extern SW B_003DD490;
extern "C" {
struct SLOTHEAP;

void AppendSlEntry(struct SL *sl, void *entry);
void *PvAllocSlotheapImpl(struct SLOTHEAP *slotheap);

void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid) {
    struct PCMD *command = (struct PCMD *)PvAllocSlotheapImpl(&B_003DD490.slotheapPcmd);
    command->type = type;
    command->oid = oid;
    AppendSlEntry(&script->slPcmd, command);
    return command;
}
}
