/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
typedef struct HandlerEntry {
    s32 (*function)(void *, s32);
    s32 argument;
    u32 globalPointer;
} HandlerEntry;
typedef struct HandlerState {
    u8 *buffer;
    u32 unknown_0x4;
    u32 unknown_0x8;
    HandlerEntry *tableNegative;
    s32 countNegative;
    HandlerEntry *tablePositive;
    s32 countPositive;
} HandlerState;
extern HandlerState B_0044EDD8;
extern void func_00234E10(void);
s32 func_0023B028(void)
{
    u128 stackBuffer[7];
    u8 *source;
    u32 count;
    s32 (*function)(void *, s32);
    u128 *from;
    u128 *to;
    s32 length;
    s32 blocks;
    s32 index;
    HandlerEntry *entry;
    u32 savedGlobalPointer;
    HandlerState *state = &B_0044EDD8;

    source = state->buffer;
    count = *source;
    length = count;
    if (count == 0)
        return 0;
    blocks = (length + 15) / 16;
    *source = 0;
    from = (u128 *)source;
    to = stackBuffer;
    if (blocks > 0) {
        do {
            *to++ = *from++;
        } while (--blocks != 0);
    }
    func_00234E10();
    index = ((s32 *)stackBuffer)[2];
    if (index < 0) {
        index &= 0x7FFFFFFF;
        if (index < state->countNegative) {
            entry = &state->tableNegative[index];
            function = entry->function;
            if (function != 0) {
                savedGlobalPointer = SwapGlobalPointerFromRegisterClobber(entry->globalPointer);
                function(stackBuffer, state->tableNegative[index].argument);
                ReadGlobalPointerClobber();
                WriteGlobalPointerClobber(savedGlobalPointer);
            }
        }
    } else {
        if (index < state->countPositive) {
            entry = &state->tablePositive[index];
            function = entry->function;
            if (function != 0) {
                savedGlobalPointer = SwapGlobalPointerFromRegisterClobber(entry->globalPointer);
                function(stackBuffer, state->tablePositive[index].argument);
                ReadGlobalPointerClobber();
                WriteGlobalPointerClobber(savedGlobalPointer);
            }
        }
    }
    MemoryBarrier();
    EnableInterrupts();
    return 0;
}
