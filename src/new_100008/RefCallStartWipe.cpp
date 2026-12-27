#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StartWipe(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3F88;

CRef RefCallStartWipe(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F88;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(2, args, &aotyp, &arg1, &arg2);
    CRef result;
    result.SetTag(TAGK_Void);
    StartWipe(object, arg1, arg2);
    return result;
}
