// SPDX-License-Identifier: GPL-3.0-or-later
#include "script.h"
extern "C" {
void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
void func_00170BA0(SCRIPT *pscript, const BYTES8 *payload) {
    PCMDPAYLOAD *command = (PCMDPAYLOAD *)PcmdAllocScript(pscript, 2, -1);
    command->payload = *payload;
}
}
