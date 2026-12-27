#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3FB0;
extern "C" void func_001F8B58(OBJ *, int, int, float, float);

CRef RefCallXfRefSetGoalRange(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3FB0;
    int arg1;
    int arg2;
    float arg3;
    float arg4;
    RefSetArgsFromSplice(4, args, &aotyp, &arg1, &arg2, &arg3, &arg4);
    CRef result;
    result.SetTag(TAGK_Void);
    func_001F8B58(object, arg1, arg2, arg3, arg4);
    return result;
}
