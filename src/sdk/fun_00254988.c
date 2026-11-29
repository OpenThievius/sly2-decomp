/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"
#include "ee.h"
void func_00254898(u32);
void func_00254910(u32);
void func_00254988(IPUSTATE *state) {
    func_00254910(1);
    state->toIpuAddress = EE_REGISTER(volatile s32, 0x1000B410);
    state->toIpuTag = EE_REGISTER(volatile s32, 0x1000B430);
    state->toIpuCount = EE_REGISTER(volatile s32, 0x1000B420);
    state->toIpuControl = EE_REGISTER(volatile s32, 0x1000B400);
    while (EE_REGISTER(volatile s32, 0x10002010) & 0xF0) {
    }
    func_00254898(0);
    state->fromIpuAddress = EE_REGISTER(volatile s32, 0x1000B010);
    state->fromIpuCount = EE_REGISTER(volatile s32, 0x1000B020);
    state->fromIpuControl = EE_REGISTER(volatile s32, 0x1000B000);
    state->bitPosition = EE_REGISTER(volatile s32, 0x10002020);
    state->control = EE_REGISTER(volatile s32, 0x10002010);
}
