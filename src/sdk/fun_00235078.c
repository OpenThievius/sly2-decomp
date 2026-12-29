#include "ps2inline.h"
#include "interrupts.h"
extern void _sceIDC(sptr, sptr);
void func_00235078(sptr argumentA, sptr argumentB)
{
    u32 enabled = ReadStatusRegister();
    enabled &= 0x10000;
    if (enabled)
        DIntr();
    _sceIDC(argumentA & 0xFFFFFFC0, argumentB & 0xFFFFFFC0);
    if (enabled)
        EIntr();
}
