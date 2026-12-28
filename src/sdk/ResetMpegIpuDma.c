#include "mpeg.h"
#include "ee.h"
#include "interrupts.h"
extern unsigned int sceIpuSync();
void ResetMpegIpuDma(MPEGDEC *mpeg)
{
    int flag;
    mpeg->commandPending = 1;
    mpeg->resetDcPredictor = 0;
    flag = DIntr();
    EE_REGISTER(volatile unsigned, 0x1000F590) = EE_REGISTER(volatile unsigned, 0x1000F520) | 0x10000;
    EE_REGISTER(volatile unsigned, 0x1000B000) = 0;
    EE_REGISTER(volatile unsigned, 0x1000B400) = 0;
    EE_REGISTER(volatile unsigned, 0x1000D400) = 0;
    EE_REGISTER(volatile unsigned, 0x1000F590) = EE_REGISTER(volatile unsigned, 0x1000F520) & 0xFFFEFFFF;
    if (flag)
        EIntr();
    EE_REGISTER(volatile unsigned, 0x1000B020) = 0;
    EE_REGISTER(volatile unsigned, 0x1000B420) = 0;
    EE_REGISTER(volatile unsigned, 0x1000D420) = 0;
    EE_REGISTER(volatile unsigned, 0x10002010) = 0x40000000;
    sceIpuSync(0, 0);
}
