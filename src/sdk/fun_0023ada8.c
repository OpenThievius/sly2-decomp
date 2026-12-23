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

extern SifState B_0044EDD8;

/* Registers the handler of a SIF command, with its argument and the caller's global pointer. */
void func_0023ADA8(int id, void (*function)(void *, void *), void *argument)
{
    if (id < 0) {
        B_0044EDD8.entries[id & 0x7FFFFFFF].function = function;
        B_0044EDD8.entries[id & 0x7FFFFFFF].argument = argument;
        B_0044EDD8.entries[id & 0x7FFFFFFF].globalPointer = ReadGlobalPointerClobber();
    } else {
        B_0044EDD8.userEntries[id].function = function;
        B_0044EDD8.userEntries[id].argument = argument;
        B_0044EDD8.userEntries[id].globalPointer = ReadGlobalPointerClobber();
    }
}
