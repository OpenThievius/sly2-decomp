#include "vu0inline.h"
#include "types.h"
#include "sly2.h"
#include "ps2inline.h"
#include "pzo_hide.h"
extern "C" {
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
s128 PosLoWorld(LO *plo);
extern float g_2be908;
extern int g_2dfb84;
}
extern "C" void AttachZone_GetAimPos(ATTACHZONE *pzone, int unused, QW *ppos)
{
    if (ppos) {
        VECTOR *pvec = (VECTOR *)ppos;
        if (g_2dfb84 != 0) {
            *ppos = PosLoWorld((LO *)pzone->field_0x15C);
            pvec->z += g_2be908;
        } else {
            *ppos = ConvertAloPos((LO *)pzone, 0, pzone->field_0x110);
            pvec->z = LaneZInGeneralRegister(PosLoWorld((LO *)pzone->field_0x15C)) + g_2be908;
        }
    }
}
