// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"

extern char RO_002AA7F0[];
extern s32 func_00234A20(s32 *parameter);
extern void func_00234A30(s32 semaphoreId);
extern void func_00234A60(s32 semaphoreId);
extern s32 SecondsToTimerTicks(s32 zero, s32 argument);
extern s32 func_0023A6C8(s32 handle, void *handler, s32 semaphoreId);
extern s32 func_00235758(void);
s32 func_00235518(s32 argument)
{
    s32 parameter[6];
    s32 semaphoreId;
    s32 result;

    if ((ReadStatusRegister() & 0x10000) == 0)
        return 0x80008008;
    parameter[1] = 1;
    parameter[5] = (s32)RO_002AA7F0;
    parameter[2] = 0;
    semaphoreId = func_00234A20(parameter);
    if (semaphoreId < 0)
        return 0x80008003;
    result = SecondsToTimerTicks(0, argument);
    result = func_0023A6C8(result, (void *)func_00235758, semaphoreId);
    if (result < 0) {
        func_00234A30(semaphoreId);
        return result;
    }
    func_00234A60(semaphoreId);
    func_00234A30(semaphoreId);
    return 0;
}
