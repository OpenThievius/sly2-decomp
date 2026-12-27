#include "types.h"
/* The class factory of a class with two bases. The primary base holds its vtable pointer at 0xC, after three words of
   which its constructor clears the first two; the second base starts at 0x114, with its vtable pointer at 0x120.
   The two vtables are the ones gcc names _vt$13CObject110EC0 and _vt$13CObject110EC0$16CSecondary110EC0. */
struct CPrimary110EC0 {
    int unk0x0;
    int unk0x4;
    int unk0x8;
    CPrimary110EC0()
    {
        unk0x0 = 0;
        unk0x4 = 0;
    }
    virtual void Virtual0();
};
struct CPrimaryBody110EC0 : CPrimary110EC0 {
    u8 unknown_0x10[0x104];
};
struct CSecondary110EC0 {
    int unk0x0[3];
    virtual void Virtual0();
};
struct CObject110EC0 : CPrimaryBody110EC0, CSecondary110EC0 {
    u8 unknown_0x124[0x1C];
    virtual void Virtual0();
};
void *func_00110EC0(void)
{
    return new CObject110EC0;
}
