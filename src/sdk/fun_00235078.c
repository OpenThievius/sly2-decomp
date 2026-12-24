#include "ps2inline.h"
#include "interrupts.h"
extern void func_00234FD0(sptr, sptr);
void func_00235078(sptr argumentA, sptr argumentB)
{
    u32 enabled = ReadStatusRegister();
    enabled &= 0x10000;
    if (enabled)
        func_00239450();
    func_00234FD0(argumentA & 0xFFFFFFC0, argumentB & 0xFFFFFFC0);
    if (enabled)
        func_002394A0();
}
