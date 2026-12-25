// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
#include "ps2inline.h"

#define DMA_CONTROL_START_FROM_MEMORY 0x101
#define IPU_TRANSFER_MAX_BYTES 0x1000

/* Starts a transfer to the IPU of up to 4 KiB, in whole quadwords: the bytes it takes. The registers are those of DMA channel 4, to the IPU:
   0x1000B420 the quadword count, 0x1000B410 the address, 0x1000B400 the control. */
s32 CbWrite__15CQueueOutputIpuiPv(void *self, u32 size, u32 address)
{
    s32 byteCount;

    byteCount = size & 0xFFFFFFF0;
    if (byteCount > IPU_TRANSFER_MAX_BYTES) {
        byteCount = IPU_TRANSFER_MAX_BYTES;
    }
    EE_REGISTER(volatile u32, 0x1000B420) = (u32)byteCount >> 4;
    EE_REGISTER(volatile u32, 0x1000B410) = EE_PHYSICAL(address);
    EE_REGISTER(volatile u32, 0x1000B400) = DMA_CONTROL_START_FROM_MEMORY;
    MemoryBarrier();
    return byteCount;
}
