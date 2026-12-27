#include "types.h"
#include "pzo_hide.h"

extern "C" {
void PostLoLoad();
extern f32 RO_002BE900;

void func_00183F50(ATTACHPT* pattach) {
    PostLoLoad();
    if (pattach->member.field_0x1C == 0) {
        pattach->member.field_0x1C = 7;
    }
    if (pattach->radius == 1e10f) {
        pattach->radius = RO_002BE900;
    }
}
}
