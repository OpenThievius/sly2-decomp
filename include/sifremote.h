/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The SDK's SIF remote calls: the client a caller binds and the packet a call travels in. sceSifCallRpc fills both;
   func_00236D60, which takes the server's answer, reads the client and has its own view of the packet. C and C++. */
#ifndef SLY2_SIFREMOTE_H
#define SLY2_SIFREMOTE_H
#include "types.h"

struct SifRpcPacket;

struct SifRpcClient {
    /* 0x00 */ struct SifRpcPacket *packet; /* the call under way */
    s32 field_0x4;
    /* 0x08 */ s32 semaphore;               /* waited on until the call ends, -1 for none */
    u8 unknown_0xC[0x8];
    s32 field_0x14;
    /* 0x18 */ u32 globalPointer;           /* the $gp of the caller, for endFunction */
    /* 0x1C */ void (*endFunction)(void *);
    /* 0x20 */ void *endData;
    s32 field_0x24;
};

struct SifRpcPacket {
    u8 unknown_0x0[0x14];
    /* 0x14 */ struct SifRpcPacket *self;
    s32 field_0x18;
    /* 0x1C */ struct SifRpcClient *client;
    /* 0x20 */ s32 rpcNumber;
    /* 0x24 */ s32 sendSize;
    /* 0x28 */ s32 receiveBuffer;
    /* 0x2C */ s32 receiveSize;
    /* 0x30 */ s32 waitFlag;
    s32 field_0x34;
};
#endif
