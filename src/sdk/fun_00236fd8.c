/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
typedef struct Request {
    int field00[5];
    int field14;
    int field18;
    int field1C;
    int field20;
} Request;
typedef struct Entry {
    int field00[2];
    int field08;
} Entry;
typedef struct Packet {
    int field00[5];
    int field14;
    int field18;
    int field1C;
    int field20;
    sptr field24;
    int field28;
} Packet;
extern Packet *_sceRpcGetFPacket(int);
extern Entry *_search_svdata(int, int);
extern int isceSifSendCmd(unsigned int, void *, int, int, int, int);
extern int func_0023A7F8(int, void *, void *);
extern int func_00236F98(int, int, int, int);
void func_00236FD8(Request *request, int arg1)
{
    Packet *packet;
    Entry *entry;
    int requestField1C;
    int requestField14;

    packet = _sceRpcGetFPacket(arg1);
    requestField14 = request->field14;
    requestField1C = request->field1C;
    packet->field1C = requestField1C;
    packet->field14 = requestField14;
    packet->field20 = 0x80000009;
    entry = _search_svdata(request->field20, arg1);
    if (entry == 0) {
        packet->field24 = 0;
        packet->field28 = 0;
    } else {
        packet->field24 = (sptr)entry;
        packet->field28 = entry->field08;
    }
    if (isceSifSendCmd(0x80000008, packet, 0x40, 0, 0, 0) == 0) {
        func_0023A7F8(0x800, func_00236F98, packet);
    }
}
