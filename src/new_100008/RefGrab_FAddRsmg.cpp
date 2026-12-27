#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_001816E8(BASIC *, int, int, int, int);
extern "C" const ARGTYPES<4> RO_002A3BF8;

CRef RefGrab_FAddRsmg(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3BF8;
    int arg1;
    int arg2;
    int arg3;
    int arg4;
    RefSetArgsFromSplice(4, args, &aotyp, &arg1, &arg2, &arg3, &arg4);
    CRef result;
    result.SetTag(TAGK_Void);
    func_001816E8(object, arg1, arg2, arg3, arg4);
    return result;
}
