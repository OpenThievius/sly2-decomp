/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ee.h"
/* The RPC layer's state at 0x44A600, handed to the four command handlers. Its first three words are the pool _sceRpcGetPacket
   allocates packets from. */
typedef struct SifRpcState {
    s32 packetCounter;     /* 0x00, _sceRpcGetPacket numbers the packets with it */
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

int DIntr(void);
int EIntr(void);
void func_0023AAF0(void);
void func_0023ADA8(unsigned int command, void *handler, void *argument);
int sceSifSendCmd(unsigned int command, void *packet, int size, int extra, int extraSize, int extraAddress);
int func_0023AAC8(int channel);
int sceSifGetReg(unsigned int index);
int sceSifSetReg(unsigned int index, int value);
void HandleSifRpcEnd(void);
void func_00236E70(void);
void func_00236FD8(void);
void HandleSifRpcCall(void);
extern s32 g_fSifRpcInitialized;
extern SifRpcPacketBuffer B_00448E00;
extern u8 B_00449600[];
extern u8 B_00449E00[];
extern SifRpcState g_sifrpcdata;

void sceSifInitRpc(void)
{
    SifRpcPacket *packet;

    DIntr();
    if (g_fSifRpcInitialized != 0) {
        EIntr();
        return;
    }
    g_fSifRpcInitialized = 1;
    EIntr();
    func_0023AAF0();
    DIntr();
    g_sifrpcdata.packets = (void *)EE_UNCACHED(&B_00448E00);
    g_sifrpcdata.table_0x14 = (void *)EE_UNCACHED(B_00449600);
    g_sifrpcdata.table_0x1c = (void *)EE_UNCACHED(B_00449E00);
    g_sifrpcdata.packetCount = 0x20;
    g_sifrpcdata.field_0xc = 0;
    g_sifrpcdata.field_0x10 = 0;
    g_sifrpcdata.count_0x18 = 0x20;
    g_sifrpcdata.field_0x24 = 0;
    g_sifrpcdata.count_0x20 = 0x20;
    g_sifrpcdata.packetCounter = 1;
    func_0023ADA8(0x80000008, HandleSifRpcEnd, &g_sifrpcdata);
    func_0023ADA8(0x80000009, func_00236FD8, &g_sifrpcdata);
    func_0023ADA8(0x8000000A, HandleSifRpcCall, &g_sifrpcdata);
    func_0023ADA8(0x8000000C, func_00236E70, &g_sifrpcdata);
    EIntr();
    if (sceSifGetReg(0x80000002) != 0)
        return;
    packet = &B_00448E00.packet;
    packet->field_0xc = 1;
    sceSifSendCmd(0x80000002, packet, 0x10, 0, 0, 0);
    while (func_0023AAC8(0) == 0) {
    }
    sceSifSetReg(0x80000002, 1);
}
