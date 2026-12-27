#include "types.h"
/* The class factory of a class with two bases. The primary base holds its vtable pointer at 0xC, after three words of
   which its constructor clears the first two; the second base starts at 0x1A4, with its vtable pointer at 0x1B0.
   The two vtables are the ones gcc names _vt$13CObject110CD0 and _vt$13CObject110CD0$16CSecondary110CD0. */
struct CPrimary110CD0 {
    int unk0x0;
    int unk0x4;
    int unk0x8;
    CPrimary110CD0()
    {
        unk0x0 = 0;
        unk0x4 = 0;
    }
    virtual void Virtual0();
};
struct CPrimaryBody110CD0 : CPrimary110CD0 {
    u8 unknown_0x10[0x194];
};
struct CSecondary110CD0 {
    int unk0x0[3];
    virtual void Virtual0();
};
struct CObject110CD0 : CPrimaryBody110CD0, CSecondary110CD0 {
    u8 unknown_0x1B4[0x2C];
    virtual void Virtual0();
};
void *func_00110CD0(void)
{
    return new CObject110CD0;
}
