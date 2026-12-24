/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ee.h"
/* The RPC layer's state at 0x44A600, handed to the four command handlers. Its first three words are the pool func_00236C28
   allocates packets from. The tables are pointers, not integers: retail's store order shows they do not alias the counts. */
typedef struct SifRpcState {
    s32 packetCounter;     /* 0x00, func_00236C28 numbers the packets with it */
    void *packets;         /* 0x04, uncached alias of B_00448E00 */
    s32 packetCount;       /* 0x08 */
    s32 field_0xc;
    s32 field_0x10;
    void *table_0x14;      /* 0x14, uncached alias of B_00449600 */
    s32 count_0x18;
    void *table_0x1c;      /* 0x1C, uncached alias of B_00449E00 */
    s32 count_0x20;
    s32 field_0x24;
} SifRpcState;
typedef struct SifRpcPacket {
    s32 field_0x0;
    s32 field_0x4;
    s32 field_0x8;
    s32 field_0xc;
} SifRpcPacket;
typedef struct SifRpcPacketBuffer {
    u8 unknown_0x0[0x40];
    SifRpcPacket packet;   /* 0x40 */
} SifRpcPacketBuffer;

int func_00239450(void);
int func_002394A0(void);
void func_0023AAF0(void);
void func_0023ADA8(unsigned int command, void *handler, void *argument);
int func_0023AFA8(unsigned int command, void *packet, int size, int extra, int extraSize, int extraAddress);
int func_0023AAC8(int channel);
int sceSifGetReg(unsigned int index);
int sceSifSetReg(unsigned int index, int value);
void func_00236D60(void);
void func_00236E70(void);
void func_00236FD8(void);
void func_002371F8(void);
extern s32 D_002C49F0;
extern SifRpcPacketBuffer B_00448E00;
extern u8 B_00449600[];
extern u8 B_00449E00[];
extern SifRpcState B_0044A600;

void sceSifInitRpc(void)
{
    SifRpcPacket *packet;

    func_00239450();
    if (D_002C49F0 != 0) {
        func_002394A0();
        return;
    }
    D_002C49F0 = 1;
    func_002394A0();
    func_0023AAF0();
    func_00239450();
    B_0044A600.packets = (void *)EE_UNCACHED(&B_00448E00);
    B_0044A600.table_0x14 = (void *)EE_UNCACHED(B_00449600);
    B_0044A600.table_0x1c = (void *)EE_UNCACHED(B_00449E00);
    B_0044A600.packetCount = 0x20;
    B_0044A600.field_0xc = 0;
    B_0044A600.field_0x10 = 0;
    B_0044A600.count_0x18 = 0x20;
    B_0044A600.field_0x24 = 0;
    B_0044A600.count_0x20 = 0x20;
    B_0044A600.packetCounter = 1;
    func_0023ADA8(0x80000008, func_00236D60, &B_0044A600);
    func_0023ADA8(0x80000009, func_00236FD8, &B_0044A600);
    func_0023ADA8(0x8000000A, func_002371F8, &B_0044A600);
    func_0023ADA8(0x8000000C, func_00236E70, &B_0044A600);
    func_002394A0();
    if (sceSifGetReg(0x80000002) != 0)
        return;
    packet = &B_00448E00.packet;
    packet->field_0xc = 1;
    func_0023AFA8(0x80000002, packet, 0x10, 0, 0, 0);
    while (func_0023AAC8(0) == 0) {
    }
    sceSifSetReg(0x80000002, 1);
}
