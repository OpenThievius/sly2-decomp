// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" void func_00254C28(u32 arg0);
extern volatile QW g_aqwQuantIpuInit[]; // volatile-ok: IPU quantiser matrix, each quadword read and stored to the IPU input FIFO (0x10007010) as retail does, ruled by Theo 2026-12-05
extern QW D_002C85A0[];

extern "C" void sceIpuInit(void)
{
    func_00254C28(1);
    *(volatile s32 *)0x10002010 = 0x40000000;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile s32 *)0x10002000 = 0;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile QW *)0x10007010 = g_aqwQuantIpuInit[0];
    *(volatile QW *)0x10007010 = g_aqwQuantIpuInit[1];
    *(volatile QW *)0x10007010 = g_aqwQuantIpuInit[2];
    *(volatile QW *)0x10007010 = g_aqwQuantIpuInit[3];
    *(volatile QW *)0x10007010 = g_aqwQuantIpuInit[4];
    *(volatile QW *)0x10007010 = g_aqwQuantIpuInit[4];
    *(volatile QW *)0x10007010 = g_aqwQuantIpuInit[4];
    *(volatile QW *)0x10007010 = g_aqwQuantIpuInit[4];
    *(volatile s32 *)0x10002000 = 0x50000000;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile s32 *)0x10002000 = 0x58000000;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile QW *)0x10007010 = D_002C85A0[0];
    *(volatile QW *)0x10007010 = D_002C85A0[1];
    *(volatile s32 *)0x10002000 = 0x60000000;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile s32 *)0x10002000 = 0x90000000;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile s32 *)0x10002010 = 0x40000000;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile s32 *)0x10002000 = 0;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
}
