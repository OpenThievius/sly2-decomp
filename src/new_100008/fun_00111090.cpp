#include "types.h"
/* The class factory of a class with two bases. The primary base holds its vtable pointer at 0xC, after three words of
   which its constructor clears the first two; the second base starts at 0x144, with its vtable pointer at 0x150.
   The two vtables are the ones gcc names _vt$13CObject111090 and _vt$13CObject111090$16CSecondary111090. */
struct CPrimary111090 {
    int unk0x0;
    int unk0x4;
    int unk0x8;
    CPrimary111090()
    {
        unk0x0 = 0;
        unk0x4 = 0;
    }
    virtual void Virtual0();
};
struct CPrimaryBody111090 : CPrimary111090 {
    u8 unknown_0x10[0x134];
};
struct CSecondary111090 {
    int unk0x0[3];
    virtual void Virtual0();
};
struct CObject111090 : CPrimaryBody111090, CSecondary111090 {
    u8 unknown_0x154[0xC];
    virtual void Virtual0();
};
void *func_00111090(void)
{
    return new CObject111090;
}
