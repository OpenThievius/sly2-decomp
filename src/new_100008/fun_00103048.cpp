#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_00208038(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3B60;

CRef func_00103048(BASIC *object, int count, CRef *args)
{
    int arg1;
    int arg2;
    int arg3;
    ARGTYPES<3> aotyp = RO_002A3B60;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    func_00208038(object, arg1, arg2, arg3);
    return result;
}
