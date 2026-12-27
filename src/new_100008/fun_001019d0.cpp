#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_0012FDE8(BASIC *, int, float, float);
extern const ARGTYPES<3> RO_002A3AD0;

CRef func_001019D0(BASIC *object, int count, CRef *args)
{
    float arg1;
    float arg2;
    int arg3;
    ARGTYPES<3> aotyp = RO_002A3AD0;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    func_0012FDE8(object, arg3, arg1, arg2);
    return result;
}
