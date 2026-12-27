#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordRumble(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3D90;

CRef RefCallRumble(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3D90;
    float arg1;
    int arg2;
    int arg3;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordRumble(object, arg1, arg2, arg3);
    return result;
}
