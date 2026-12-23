/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pad.h"

extern "C" {
int func_00236960(const char *format, ...);
void *memset(void *destination, int value, unsigned int count);
s32 sceSifCallRpc(PADCLIENT *client, s32 command, s32 mode, void *send, s32 sendSize, void *receive, s32 receiveSize, void *endFunction, void *endData);
extern s32 D_002C830C;
extern PADCLIENT B_00450580[];
extern PADPORT B_004505D0[];
extern PADACTBLOCK B_004506C0[][4];
extern PADOPENREQUEST B_004507C0;

/* opens a pad port: readies the two halves of its buffer, asks the server to open it and fills in its slot; the server's answer */
s32 scePadPortOpen(s32 port, s32 slot, PADFRAME *frames)
{
    s32 index;
    PADFRAME *frame;
    PADOPENREQUEST *request;
    if (((uptr)frames & 0x3F) != 0) {
        if (D_002C830C != 0)
            func_00236960("libpad: buffer addr is not 64 byte align. %08x\n", frames);
        return 0;
    }
    if (B_004505D0[port].slot[slot].opened == 1) {
        if (D_002C830C != 0)
            func_00236960("libpad: pad port is already open [%d][%d]\n", port, slot);
        return 0;
    }
    for (index = 0, frame = frames; index < 2; index++, frame++) {
        frame->counter = 0;
        frame->state = 5;
        frame->requestState = 2;
        frame->field_0x67 = 0;
        memset(frame, 0xFF, 0x20);
        frame->length = 0;
    }
    request = &B_004507C0;
    request->command = 1;
    request->port = port;
    request->slot = slot;
    request->frames = frames;
    if (sceSifCallRpc(B_00450580, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0)
        return 0;
    PADACT *act = &B_004506C0[port][slot].act;
    PADACT *dest = request->dmaDestination;
    B_004505D0[port].slot[slot].opened = 1;
    B_004505D0[port].slot[slot].dmaDestination = dest;
    B_004505D0[port].slot[slot].frames = frames;
    B_004505D0[port].slot[slot].act = act;
    act->counter = 0;
    B_004505D0[port].slot[slot].dmaId = 0;
    return request->result;
}
}
