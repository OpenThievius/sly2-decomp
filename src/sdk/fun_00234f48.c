#include "ps2inline.h"
extern s32 func_00239450(void);
extern void func_002394A0(void);
extern void func_00234EA0(sptr, sptr);
void func_00234F48(sptr argumentA, sptr argumentB)
{
    u32 enabled = ReadStatusRegister();
    enabled &= 0x10000;
    if (enabled)
        func_00239450();
    func_00234EA0(argumentA & 0xFFFFFFC0, argumentB & 0xFFFFFFC0);
    if (enabled)
        func_002394A0();
}
