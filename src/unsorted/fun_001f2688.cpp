#include "sly2.h"
#include "so.h"
#include "ro.h"
extern "C" void func_001F2688(SO *pso, float v)
{
    pso->field_0x13C = v;
    RO *pro = pso->field_0x134;
    if (pro && (void *)pro->field_0x0 == (void *)pso) pro->sShadow = v;
}
