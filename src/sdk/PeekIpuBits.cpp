#include "types.h"
#include "ee.h"
#include "mpeg.h"
extern "C" {
s64 WaitIpuData(char *);
void func_00252358(char *);
unsigned PeekIpuBits(MPEGDEC *decoder, int count) {
    if (decoder->commandPending != 0 || decoder->bitsAvailable < count) {
        func_00252358((char *)decoder);
        EE_REGISTER(volatile u32, 0x10002000) = 0x40000000;
        decoder->commandPending = 0;
        decoder->commandState = 0x40000000;
        decoder->topBits = (int)WaitIpuData((char *)decoder);
        decoder->bitsAvailable = 32;
    }
    return (unsigned)decoder->topBits >> -count;
}
}
