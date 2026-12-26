#include "types.h"
#include "pzo_hide.h"

extern "C" {
void PostLoLoad();
extern f32 RO_002BE900;

void func_00183F50(ATTACHPT* attach) {
    PostLoLoad();
    if (attach->member.field_0x1C == 0) {
        attach->member.field_0x1C = 7;
    }
    if (attach->radius == 1e10f) {
        attach->radius = RO_002BE900;
    }
}
}
