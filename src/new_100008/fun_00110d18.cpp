#include "types.h"
/* The class factory of a class with two bases. The primary base holds its vtable pointer at 0xC, after three words of
   which its constructor clears the first two; the second base starts at 0x1A4, with its vtable pointer at 0x1B0.
   The two vtables are the ones gcc names _vt$13CObject110D18 and _vt$13CObject110D18$16CSecondary110D18. */
struct CPrimary110D18 {
    int unk0x0;
    int unk0x4;
    int unk0x8;
    CPrimary110D18()
    {
        unk0x0 = 0;
        unk0x4 = 0;
    }
    virtual void Virtual0();
};
struct CPrimaryBody110D18 : CPrimary110D18 {
    u8 unknown_0x10[0x194];
};
struct CSecondary110D18 {
    int unk0x0[3];
    virtual void Virtual0();
};
struct CObject110D18 : CPrimaryBody110D18, CSecondary110D18 {
    u8 unknown_0x1B4[0xC];
    virtual void Virtual0();
};
void *func_00110D18(void)
{
    return new CObject110D18;
}
