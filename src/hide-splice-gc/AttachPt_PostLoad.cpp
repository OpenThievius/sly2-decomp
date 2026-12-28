#include "types.h"
#include "pzo_hide.h"

extern "C" void PostLoLoad(LO *plo);
extern "C" {
extern f32 RO_002BE900;

void AttachPt_PostLoad(ATTACHPT* pattach) {
    PostLoLoad((LO *)pattach);
    if (pattach->member.field_0x1C == 0) {
        pattach->member.field_0x1C = 7;
    }
    if (pattach->radius == 1e10f) {
        pattach->radius = RO_002BE900;
    }
}
}
