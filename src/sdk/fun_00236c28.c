/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "interrupts.h"
#include "sifremote.h"
struct SifRpcPacket *func_00236C28(struct SifRpcPacketPool *pool)
{
    int index;
    int generation;
    struct SifRpcPacket *packet;
    func_00239450();
    packet = pool->packets;
    for (index = 0; index < pool->count; index++, packet++) {
        if (!(packet->flags & 1)) {
            packet->flags = (index << 16) | 5;
            pool->counter++;
            if (pool->counter == 1) {
                pool->counter++;
                generation = 1;
            } else {
                generation = pool->counter;
            }
            packet->self = packet;
            packet->field_0x18 = generation;
            func_002394A0();
            return packet;
        }
    }
    func_002394A0();
    return 0;
}
