// SPDX-License-Identifier: GPL-3.0-or-later
#include "script.h"
extern "C" {
/* allocates a type 1 command and copies the 8-byte payload into it */
void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
void func_00170B60(SCRIPT *pscript, const BYTES8 *payload) {
    PCMDPAYLOAD *command = (PCMDPAYLOAD *)PcmdAllocScript(pscript, 1, -1);
    command->payload = *payload;
}
}
