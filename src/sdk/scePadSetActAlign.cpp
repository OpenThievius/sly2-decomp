/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pad.h"
extern "C" {
s32 scePadSetReqState(s32 port, s32 slot, s32 state);
s32 sceSifCallRpc(PADCLIENT *client, s32 command, s32 mode, void *send, s32 sendSize, void *receive, s32 receiveSize, void *endFunction, void *endData);
extern PADCLIENT g_clientdataPad[];
extern PADREQUEST g_abPadRpc;
s32 scePadSetActAlign(s32 port, s32 slot, u8 *data) {
    PADREQUEST *request = &g_abPadRpc;
    request->command = 8;
    request->port = port;
    request->slot = slot;
    for (s32 index = 0; index < 6; index++) {
        request->arguments.bytes[index] = data[index];
    }
    if (sceSifCallRpc(g_clientdataPad, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (request->result == 1) {
        scePadSetReqState(port, slot, 2);
    }
    return request->result;
}
}
