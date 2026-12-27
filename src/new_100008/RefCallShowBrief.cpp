#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordShowBrief(BASIC *, int, float, int);
extern const ARGTYPES<3> RO_002A3E90;

CRef RefCallShowBrief(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3E90;
    int arg1;
    float arg2;
    int arg3;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordShowBrief(object, arg1, arg2, arg3);
    return result;
}
