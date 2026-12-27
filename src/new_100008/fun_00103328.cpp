#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_00207FF8(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3B60;

CRef Thunk_103328(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3B60;
    int arg1;
    int arg2;
    int arg3;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    func_00207FF8(object, arg1, arg2, arg3);
    return result;
}
