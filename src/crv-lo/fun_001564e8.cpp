// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "bytes8.h"
struct CLoSub1564E8 {
    u8 unknown_0x0[0x40];
    int flags;
    u8 unknown_0x44[0x10];
    float field_0x54;
    BYTES8 field_0x58;
    float field_0x60;
};
extern "C" {
extern "C" void InitLo(void *);
extern float D_002BDCD0;
extern BYTES8 D_002BDCD8;
void func_001564E8(CLoSub1564E8 *plo)
{
    InitLo(plo);
    plo->field_0x54 = D_002BDCD0;
    plo->field_0x58 = D_002BDCD8;
    plo->field_0x60 = 0.25f;
    plo->flags |= 0x40;
}
}
