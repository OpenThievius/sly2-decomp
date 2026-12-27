#include "types.h"
/* The class factory of a class with two bases. The primary base holds its vtable pointer at 0xC, after three words of
   which its constructor clears the first two; the second base starts at 0xF4, with its vtable pointer at 0x100.
   The two vtables are the ones gcc names _vt$13CObject1112F0 and _vt$13CObject1112F0$16CSecondary1112F0. */
struct CPrimary1112F0 {
    int unk0x0;
    int unk0x4;
    int unk0x8;
    CPrimary1112F0()
    {
        unk0x0 = 0;
        unk0x4 = 0;
    }
    virtual void Virtual0();
};
struct CPrimaryBody1112F0 : CPrimary1112F0 {
    u8 unknown_0x10[0xE4];
};
struct CSecondary1112F0 {
    int unk0x0[3];
    virtual void Virtual0();
};
struct CObject1112F0 : CPrimaryBody1112F0, CSecondary1112F0 {
    u8 unknown_0x104[0x9C];
    virtual void Virtual0();
};
void *func_001112F0(void)
{
    return new CObject1112F0;
}
