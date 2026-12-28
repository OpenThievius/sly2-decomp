#include "ps2inline.h"
#include "interrupts.h"
extern void _sceSDC(sptr, sptr);
void func_00234F48(sptr argumentA, sptr argumentB)
{
    u32 enabled = ReadStatusRegister();
    enabled &= 0x10000;
    if (enabled)
        DIntr();
    _sceSDC(argumentA & 0xFFFFFFC0, argumentB & 0xFFFFFFC0);
    if (enabled)
        EIntr();
}
