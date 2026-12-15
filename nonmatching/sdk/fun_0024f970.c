// SPDX-License-Identifier: GPL-3.0-or-later
#include "mpeg.h"
extern char RO_002AC4E0[];
void func_0024FA38(MPEGDEC *, char *);
int func_0024B670(void *, s32 *);
int func_00239450(void);
void func_002394A0(void);
void func_0024F970(MPEGDEC *decoder)
{
    s32 cmd;
    int flag;
    func_0024FA38(decoder, RO_002AC4E0);
    cmd = 2;
    func_0024B670((void *)(uptr)decoder->field_0x868, &cmd);
    *(volatile u32 *)0x10002010 = 0x40000000;
    cmd = 3;
    func_0024B670((void *)(uptr)decoder->field_0x868, &cmd);
    flag = func_00239450();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = 0;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (flag) {
        func_002394A0();
    }
    *(volatile u32 *)0x1000B020 = 0;
}
