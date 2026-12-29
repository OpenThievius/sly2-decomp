#include "clock.h"
#include "guard.h"
extern float D_002C3DB4;
extern "C" int func_0020A7E0(float *alert)
{
    return D_002C3DB4 < g_2dded0.t - ((ALERT *)alert)->tState;
}
