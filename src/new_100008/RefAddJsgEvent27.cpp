#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<6> RO_002A3D18;
extern "C" void func_001E0CB8(BASIC *, int, int, int, int, int, float);

extern "C" CRef RefAddJsgEvent27(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3D18;
    int arg0;
    int arg1;
    int arg2;
    float arg3;
    int arg4;
    int arg5;
    RefSetArgsFromSplice(6, args, &aotyp, &arg0, &arg1, &arg2, &arg3, &arg4, &arg5);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E0CB8(object, arg0, arg1, arg2, arg4, arg5, arg3);
    return ref;
}
