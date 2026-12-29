#include "ee.h"
#include "interrupts.h"
extern void sceIpuInit();
int sceMpegInit(void)
{
    int flag = DIntr();
    EE_REGISTER(volatile unsigned, 0x1000F590) = EE_REGISTER(volatile unsigned, 0x1000F520) | 0x10000;
    EE_REGISTER(volatile unsigned, 0x1000B000) &= 0xFFFFFEFF;
    EE_REGISTER(volatile unsigned, 0x1000B400) &= 0xFFFFFEFF;
    EE_REGISTER(volatile unsigned, 0x1000F590) = EE_REGISTER(volatile unsigned, 0x1000F520) & 0xFFFEFFFF;
    if (flag)
        EIntr();
    EE_REGISTER(volatile unsigned, 0x1000B020) = 0;
    EE_REGISTER(volatile unsigned, 0x1000B420) = 0;
    sceIpuInit();
    return 1;
}
