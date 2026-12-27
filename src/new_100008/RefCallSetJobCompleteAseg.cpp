#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SetJobCompleteAseg(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3B88;

CRef RefCallSetJobCompleteAseg(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3B88;
    int arg1;
    int arg2;
    int arg3;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    SetJobCompleteAseg(object, arg1, arg2, arg3);
    return result;
}
