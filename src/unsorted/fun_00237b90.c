/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"

/* the callback record of SIF command 0x80000013, as func_00237BD8 registers it (B_0044BE00) */
struct StdioCallback
{
    void (*function)(void *);
    void *argument;
};

extern u32 B_0044BE40; /* the program's own global pointer */

/* SIF command handler: runs the registered callback, when there is one, with the program's global pointer */
void func_00237B90(void *packet, struct StdioCallback *record)
{
    u32 savedGlobalPointer;
    if (record->function != 0)
    {
        savedGlobalPointer = SwapGlobalPointer(&B_0044BE40);
        record->function(record->argument);
        WriteGlobalPointer(savedGlobalPointer);
    }
    MemoryBarrier();
    EnableInterrupts();
}
