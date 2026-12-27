// SPDX-License-Identifier: GPL-3.0-or-later
#include "script.h"
extern "C" {
/* allocates a type 1 command and copies the 8-byte payload into it */
void *PcmdAllocScript(SCRIPT *, int, int);
void func_00170B60(SCRIPT *script, const BYTES8 *payload) {
    PCMDPAYLOAD *command = (PCMDPAYLOAD *)PcmdAllocScript(script, 1, -1);
    command->payload = *payload;
}
}
