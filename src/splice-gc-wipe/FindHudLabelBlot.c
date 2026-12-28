#include "types.h"

struct HudLabelBlot {
    u8 unknown_0x0[0x28];
    void *field_0x28;
};

void *PloFindSwObject_thunk(s32 *, s32, s32, s32);
extern s32 g_sw;

void FindHudLabelBlot(struct HudLabelBlot *blot) {
    blot->field_0x28 = PloFindSwObject_thunk(&g_sw, 0x405, 0x371, 0);
}
