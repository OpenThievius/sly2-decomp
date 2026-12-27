#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_00207D98(BASIC *, CRef *, int, float, float, float, float);
extern const ARGTYPES<6> RO_002A3B48;

CRef func_00102E28(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3B48;
    CRef list;
    list.m_tagk = TAGK_Nil;
    int idJump;
    float arg3, arg4, arg5, arg6;
    RefSetArgsFromSplice(6, args, &aotyp, &list, &idJump, &arg3, &arg4, &arg5, &arg6);
    CRef result;
    result.SetTag(TAGK_Void);
    func_00207D98(object, &list, idJump, arg3, arg4, arg5, arg6);
    return result;
}
