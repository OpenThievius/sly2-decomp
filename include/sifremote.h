/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The SDK's SIF remote calls: the client a caller binds and the packet a call travels in. sceSifCallRpc fills both;
   HandleSifRpcEnd, which takes the server's answer, reads the client and has its own view of the packet. C and C++. */
#ifndef SLY2_SIFREMOTE_H
#define SLY2_SIFREMOTE_H
#include "types.h"

struct SifRpcPacket;

struct SifRpcClient {
    /* 0x00 */ struct SifRpcPacket *packet; /* the call under way */
    s32 field_0x4;
    /* 0x08 */ s32 semaphore;               /* waited on until the call ends, -1 for none */
    u8 unknown_0xC[0x4];
    s32 field_0x10;                      /* sceSifBindRpc clears it */
    s32 field_0x14;
    /* 0x18 */ u32 globalPointer;           /* the $gp of the caller, for endFunction */
    /* 0x1C */ void (*endFunction)(void *);
    /* 0x20 */ void *endData;
    /* 0x24 */ s32 field_0x24;           /* the server's answer to sceSifBindRpc: 0 until the IOP module has registered the service; its callers bind until it is set */
};

struct SifRpcPacket {
    u8 unknown_0x0[0x10];
    /* 0x10 */ u32 flags;                /* _sceRpcGetPacket: index << 16 | 5; bit 0 marks a packet in use */
    /* 0x14 */ struct SifRpcPacket *self;
    /* 0x18 */ s32 field_0x18;           /* _sceRpcGetPacket numbers the packets with the pool's counter */
    /* 0x1C */ struct SifRpcClient *client;
    /* 0x20 */ s32 rpcNumber;
    /* 0x24 */ s32 sendSize;
    /* 0x28 */ s32 receiveBuffer;
    /* 0x2C */ s32 receiveSize;
    /* 0x30 */ s32 waitFlag;
    s32 field_0x34;
    u8 unknown_0x38[0x8];
};

/* The first words of the RPC layer's state at 0x44A600: the packets _sceRpcGetPacket hands out */
struct SifRpcPacketPool {
    /* 0x0 */ s32 counter;
    /* 0x4 */ struct SifRpcPacket *packets;
    /* 0x8 */ s32 count;
};
#endif
