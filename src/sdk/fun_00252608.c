#include "ps2inline.h"
#include "mpeg.h"
#include "ee.h"
extern int func_00239450();
extern void func_002394A0();
extern char D_451E80[];
void func_00252608(MPEGDEC *decoder)
{
    int index;
    int count;
    int flag;
    u64 *tag;
    int slot;
    if (decoder->sameFrame == 0) {
    index = decoder->bufferIndex;
    count = decoder->buffers[index].blockCount;
    tag = (u64 *)(EE_PHYSICAL((uptr)D_451E80) | 0x20000000);
    for (slot = 0; slot < count; slot++) {
        uptr first = (uptr)decoder->buffers[index].upper[slot];
        uptr second = (uptr)decoder->buffers[index].lower[slot];
        u64 head = ((u64)EE_PHYSICAL(first) << 32) | 0x30000000UL;
        u64 last = (slot == count - 1) ? 0 : 3;
        u64 tail = ((u64)EE_PHYSICAL(second) << 32) | (last << 28);
        head |= 0x30;
        tail |= 0x30;
        tag[0] = head;
        tag[2] = tail;
        tag += 4;
    }
    flag = func_00239450();
    MemoryBarrier();
    EE_REGISTER(volatile unsigned, 0x1000D480) = (unsigned)DMA_ADDRESS(decoder->buffers[decoder->bufferIndex].base);
    EE_REGISTER(volatile unsigned, 0x1000D430) = (unsigned)DMA_ADDRESS(D_451E80);
    EE_REGISTER(volatile unsigned, 0x1000D420) = 0;
    EE_REGISTER(volatile unsigned, 0x1000D400) = 0x105;
    if (flag) {
        func_002394A0();
        return;
    }
    }
}
