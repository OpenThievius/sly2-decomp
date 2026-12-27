#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<5> RO_002A3C98;
extern "C" void AddSeqRecordSetSmGoal(BASIC *, int, int, int, int, int);

CRef RefCallSetSmGoal(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3C98;
    int arg1;
    int arg2;
    int arg3;
    int arg4;
    int arg5;
    RefSetArgsFromSplice(5, args, &aotyp, &arg1, &arg2, &arg3, &arg4, &arg5);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordSetSmGoal(object, arg1, arg2, arg3, arg4, arg5);
    return result;
}
