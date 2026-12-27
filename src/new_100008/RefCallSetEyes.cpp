#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordSetEyes(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3DB0;

CRef RefCallSetEyes(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3DB0;
    int arg1;
    int arg2;
    float arg3;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordSetEyes(object, arg3, arg1, arg2);
    return result;
}
