#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void Chaser_SetStateAnim(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A4088;

CRef RefChaser_SetStateAnim(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A4088;
    int arg1;
    int arg2;
    int arg3;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    Chaser_SetStateAnim(object, arg1, arg2, arg3);
    return result;
}
