#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_00207E08(BASIC *, CRef *, int, float, float, float, float);
extern const ARGTYPES<6> RO_002A3B48;

CRef func_00102F38(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3B48;
    CRef value;
    value.m_tagk = TAGK_Nil;
    int oid;
    float arg3, arg4, arg5, arg6;
    RefSetArgsFromSplice(6, args, &aotyp, &value, &oid, &arg3, &arg4, &arg5, &arg6);
    CRef result;
    result.SetTag(TAGK_Void);
    func_00207E08(object, &value, oid, arg3, arg4, arg5, arg6);
    return result;
}
