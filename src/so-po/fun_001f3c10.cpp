#include "so.h"
#include "sw.h"
#include "ro.h"
extern SW B_003DD490;
struct MATRIX4;
extern "C" void func_001A4478(SW *psw, MATRIX4 *pmat, RO *pro);
extern "C" void func_001F3C10(SO *pso)
{
    RO *pro = pso->field_0x134;
    if (pro != 0 && pro->field_0xC != B_003DD490.field_0x3D60) {
        func_001A4478(&B_003DD490, 0, pro);
        pso->field_0x134->field_0xC = B_003DD490.field_0x3D60;
    }
}
