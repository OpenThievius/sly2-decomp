// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
#include "ps2inline.h"

/* DMA channel 4, to the IPU: the control, the address and the quadword count */
#define D4_CHCR 0x1000B400
#define D4_MADR 0x1000B410
#define D4_QWC 0x1000B420
#define DMA_CONTROL_START_FROM_MEMORY 0x101
#define IPU_TRANSFER_MAX_BYTES 0x1000

/* Starts a transfer to the IPU of up to 4 KiB, in whole quadwords, and gives the bytes it takes. */
s32 CbWrite__15CQueueOutputIpuiPv(void *self, u32 size, u32 address)
{
    s32 byteCount = size & 0xFFFFFFF0;
    if (byteCount > IPU_TRANSFER_MAX_BYTES) {
        byteCount = IPU_TRANSFER_MAX_BYTES;
    }
    EE_REGISTER(volatile u32, D4_QWC) = (u32)byteCount >> 4;
    EE_REGISTER(volatile u32, D4_MADR) = EE_PHYSICAL(address);
    EE_REGISTER(volatile u32, D4_CHCR) = DMA_CONTROL_START_FROM_MEMORY;
    MemoryBarrier();
    return byteCount;
}
