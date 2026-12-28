#include "types.h"
// SPDX-License-Identifier: GPL-3.0-or-later
// Virtual0 is declared here and defined elsewhere, so this file does not emit the vtable.
// The class factory of a 0x460-byte object with its vtable pointer at 0xC: the constructor clears two words and runs a
// loop over 32 members that does nothing.
struct CPrimary1110D8 {
    int unk0x0;
    int unk0x4;
    int unk0x8;
    CPrimary1110D8()
    {
        unk0x0 = 0;
        unk0x4 = 0;
    }
    virtual void Virtual0();
};
struct CObject1110D8 : CPrimary1110D8 {
    u8 unknown_0x10[0x450];
    virtual void Virtual0();
    CObject1110D8()
    {
        for (int index = 31; index != -1; index--) {
        }
    }
};
extern "C" void *func_001110D8(void)
{
    return new CObject1110D8;
}
