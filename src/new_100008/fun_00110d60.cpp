#include "types.h"
/* The class factory of a class with two bases. The primary base holds its vtable pointer at 0xC, after three words of
   which its constructor clears the first two; the second base starts at 0x1A4, with its vtable pointer at 0x1B0.
   The two vtables are the ones gcc names _vt$13CObject110D60 and _vt$13CObject110D60$16CSecondary110D60. */
struct CPrimary110D60 {
    int unk0x0;
    int unk0x4;
    int unk0x8;
    CPrimary110D60()
    {
        unk0x0 = 0;
        unk0x4 = 0;
    }
    virtual void Virtual0();
};
struct CPrimaryBody110D60 : CPrimary110D60 {
    u8 unknown_0x10[0x194];
};
struct CSecondary110D60 {
    int unk0x0[3];
    virtual void Virtual0();
};
struct CObject110D60 : CPrimaryBody110D60, CSecondary110D60 {
    u8 unknown_0x1B4[0x1C];
    virtual void Virtual0();
};
void *func_00110D60(void)
{
    return new CObject110D60;
}
