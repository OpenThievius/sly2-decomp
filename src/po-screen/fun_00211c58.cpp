#include "blot.h"
/* the 0x130-byte blot func_00112CD0 allocates (vtable D_002C9670): its own words start at 0x110 */
struct BLOTPLAINVIEW : BLOTVIEW {
    u8 unknown_0x108[0x8];
    s32 field_0x110;
    s32 field_0x114;
    s32 field_0x118;
    s32 field_0x11C;
    s32 field_0x120;
};
extern "C" {
BLOTVIEW *Blot_Construct(BLOTVIEW *blot);
extern s32 D_002C9670;
BLOTPLAINVIEW *func_00211C58(BLOTPLAINVIEW *pblot) {
    Blot_Construct(pblot);
    pblot->field_0x110 = -1;
    pblot->vtable = &D_002C9670;
    pblot->field_0x114 = -1;
    pblot->field_0x118 = -1;
    pblot->field_0x11C = -1;
    pblot->field_0x120 = -1;
    return pblot;
}
}
