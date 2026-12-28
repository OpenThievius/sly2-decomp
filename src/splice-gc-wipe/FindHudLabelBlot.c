#include "types.h"
struct LO;
struct SW;

struct HudLabelBlot {
    u8 unknown_0x0[0x28];
    void *field_0x28;
};

struct LO *PloFindSwObject_thunk(struct SW *psw, s32 grffso, s32 oid, struct LO *ploContext);
extern s32 g_sw;

void FindHudLabelBlot(struct HudLabelBlot *blot) {
    blot->field_0x28 = PloFindSwObject_thunk(&g_sw, 0x405, 0x371, 0);
}
