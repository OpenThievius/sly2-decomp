#include "types.h"
/* The class factory of a class with two bases. The primary base holds its vtable pointer at 0xC, after three words of
   which its constructor clears the first two; the second base starts at 0xF4, with its vtable pointer at 0x100.
   The two vtables are the ones gcc names _vt$13CObject111260 and _vt$13CObject111260$16CSecondary111260. */
struct CPrimary111260 {
    int unk0x0;
    int unk0x4;
    int unk0x8;
    CPrimary111260()
    {
        unk0x0 = 0;
        unk0x4 = 0;
    }
    virtual void Virtual0();
};
struct CPrimaryBody111260 : CPrimary111260 {
    u8 unknown_0x10[0xE4];
};
struct CSecondary111260 {
    int unk0x0[3];
    virtual void Virtual0();
};
struct CObject111260 : CPrimaryBody111260, CSecondary111260 {
    u8 unknown_0x104[0x7C];
    virtual void Virtual0();
};
void *func_00111260(void)
{
    return new CObject111260;
}
