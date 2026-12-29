#include "so.h"
#include "sw.h"
#include "ro.h"
extern SW g_sw;
struct MATRIX4;
extern "C" void BuildObjectLightPacket(SW *psw, MATRIX4 *pmat, RO *pro);
extern "C" void RefreshSoRenderOptions(SO *pso)
{
    RO *pro = pso->field_0x134;
    if (pro != 0 && pro->field_0xC != g_sw.field_0x3D60) {
        BuildObjectLightPacket(&g_sw, 0, pro);
        pso->field_0x134->field_0xC = g_sw.field_0x3D60;
    }
}
