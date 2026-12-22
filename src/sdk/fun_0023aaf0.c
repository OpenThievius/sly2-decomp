/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ee.h"
typedef struct SifEntry {
    void (*function)();
    void *argument;
    int unused;
} SifEntry;
typedef struct SifState {
    void *sendUncached;    /* 0x00, the uncached alias of the send buffer */
    void *receiveUncached; /* 0x04, the same for the receive buffer */
    int registerValue;
    void *entries;         /* 0x0C, the SifEntry table B_0044EE00 */
    int count;
    int field14;
    int field18;
    u32 *list;
} SifState;
typedef struct SifPacket {
    char pad0[0xC];
    int field0C;
    void *buffer;
} SifPacket;
int AddDmacHandler(int channel, int (*handler)(int), int next);
void FlushCache(int);
int func_00235248(int);
int func_00239450(void);
int func_002394A0(void);
int func_0023AFA8(unsigned int, void *, int, int, int, int);
int sceSifGetReg(unsigned int);
void sceSifSetDChain();
int sceSifSetReg(unsigned int, int);
extern char B_0044ED00[];
extern char B_0044ED80[];
extern SifPacket B_0044EDC0;
extern int B_0044EDD4;
extern SifState B_0044EDD8;
extern SifEntry B_0044EE00[32];
extern u32 B_0044EF80[32];
extern int D_002C5A60;
void func_0023AA98();
void func_0023AAB8();
int func_0023B028(int channel);

void func_0023AAF0(void)
{
    int index;
    int registerValue;
    int value;
    func_00239450();
    if (D_002C5A60 != 0) {
        func_002394A0();
        return;
    }
    D_002C5A60 = 1;
    B_0044EDD8.sendUncached = (void *)EE_UNCACHED(B_0044ED00);
    B_0044EDD8.receiveUncached = (void *)EE_UNCACHED(B_0044ED80);
    B_0044EDD8.registerValue = 0;
    B_0044EDD8.entries = B_0044EE00;
    B_0044EDD8.count = 0x20;
    B_0044EDD8.field14 = 0;
    B_0044EDD8.field18 = 0;
    B_0044EDD8.list = B_0044EF80;
    for (index = 0; index < 32; index++) {
        B_0044EE00[index].function = 0;
        B_0044EE00[index].argument = 0;
    }
    for (index = 0; index < 32; index++) {
        B_0044EF80[index] = 0;
    }
    B_0044EE00[0].function = func_0023AAB8;
    B_0044EE00[1].function = func_0023AA98;
    B_0044EE00[0].argument = &B_0044EDD8;
    B_0044EE00[1].argument = &B_0044EDD8;
    func_002394A0();
    FlushCache(0);
    if (EE_REGISTER(volatile u32, 0x1000E010) & 0x20)
        EE_REGISTER(volatile u32, 0x1000E010) = 0x20;
    if (!(EE_REGISTER(volatile u32, 0x1000C000) & 0x100))
        sceSifSetDChain();
    B_0044EDD4 = AddDmacHandler(5, func_0023B028, 0);
    func_00235248(5);
    registerValue = sceSifGetReg(0x80000000);
    B_0044EDD8.registerValue = registerValue;
    if (registerValue != 0) {
        B_0044EDC0.buffer = B_0044ED00;
        func_0023AFA8(0x80000000, &B_0044EDC0, 0x14, 0, 0, 0);
        return;
    }
    while (!(sceSifGetReg(4) & 0x20000)) {
    }
    value = sceSifGetReg(2);
    B_0044EDD8.registerValue = value;
    sceSifSetReg(0x80000000, value);
    sceSifSetReg(0x80000001, (int)&B_0044EDD8);
    B_0044EDC0.field0C = 0;
    B_0044EDC0.buffer = B_0044ED00;
    func_0023AFA8(0x80000002, &B_0044EDC0, 0x14, 0, 0, 0);
}
