/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pad.h"
extern "C" {
s32 scePadSetReqState(s32 port, s32 slot, s32 state);
s32 sceSifCallRpc(PADCLIENT *client, s32 command, s32 mode, void *send, s32 sendSize, void *receive, s32 receiveSize, void *endFunction, void *endData);
extern PADCLIENT g_clientdataPad[];
extern PADREQUEST g_abPadRpc;
s32 scePadSetMainMode(s32 port, s32 slot, s32 argument0, s32 argument1) {
    g_abPadRpc.arguments.main.argument0 = argument0;
    g_abPadRpc.arguments.main.argument1 = argument1;
    g_abPadRpc.command = 6;
    g_abPadRpc.port = port;
    g_abPadRpc.slot = slot;
    if (sceSifCallRpc(g_clientdataPad, 1, 0, &g_abPadRpc, 0x80, &g_abPadRpc, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (g_abPadRpc.result == 1) {
        scePadSetReqState(port, slot, 2);
    }
    return g_abPadRpc.result;
}
}
