#include "types.h"
/* The class factory of a class with two bases. The primary base holds its vtable pointer at 0xC, after three words of
   which its constructor clears the first two; the second base starts at 0xF4, with its vtable pointer at 0x100.
   The two vtables are the ones gcc names _vt$13CObject111218 and _vt$13CObject111218$16CSecondary111218. */
struct CPrimary111218 {
    int unk0x0;
    int unk0x4;
    int unk0x8;
    CPrimary111218()
    {
        unk0x0 = 0;
        unk0x4 = 0;
    }
    virtual void Virtual0();
};
struct CPrimaryBody111218 : CPrimary111218 {
    u8 unknown_0x10[0xE4];
};
struct CSecondary111218 {
    int unk0x0[3];
    virtual void Virtual0();
};
struct CObject111218 : CPrimaryBody111218, CSecondary111218 {
    u8 unknown_0x104[0xC];
    virtual void Virtual0();
};
void *func_00111218(void)
{
    return new CObject111218;
}
