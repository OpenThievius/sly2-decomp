/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"

/* The packet a SIF command handler receives: the 16-byte command header, whose last word is the sender's option. */
typedef struct SifCommandHeader {
    u32 sizes;
    void *destination;
    s32 command;
    s32 option;
} SifCommandHeader;

extern u32 B_00450840;           /* the callback's own $gp */
extern void (*B_00450844)(s32);  /* the callback, null when none is set */

/* Interrupt handler: passes the packet's option word to the registered callback, under the callback's own $gp. */
void func_00242E48(SifCommandHeader *packet)
{
    u32 savedGlobalPointer;

    if (B_00450844 != 0) {
        savedGlobalPointer = SwapGlobalPointer(&B_00450840);
        B_00450844(packet->option);
        WriteGlobalPointer(savedGlobalPointer);
    }
    MemoryBarrier();
    EnableInterrupts();
}
