/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"

typedef struct SifHandler {
    void (*function)(void *, void *);
    void *argument;
    u32 globalPointer;
} SifHandler;

typedef struct SifState {
    void *sendUncached;
    void *receiveUncached;
    void *registerValue;
    SifHandler *entries; /* the system commands: ids with the top bit set */
    int count;
    SifHandler *userEntries;
} SifState;

extern SifState g_sifcmddata;

/* Registers the handler of a SIF command, with its argument and the caller's global pointer. */
void func_0023ADA8(int id, void (*function)(void *, void *), void *argument)
{
    if (id < 0) {
        g_sifcmddata.entries[id & 0x7FFFFFFF].function = function;
        g_sifcmddata.entries[id & 0x7FFFFFFF].argument = argument;
        g_sifcmddata.entries[id & 0x7FFFFFFF].globalPointer = ReadGlobalPointerClobber();
    } else {
        g_sifcmddata.userEntries[id].function = function;
        g_sifcmddata.userEntries[id].argument = argument;
        g_sifcmddata.userEntries[id].globalPointer = ReadGlobalPointerClobber();
    }
}
