#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3E38;
extern "C" void AddSeqRecordWaitForButton(BASIC *, int, int);

CRef RefCallWaitForButton(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3E38;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(2, args, &aotyp, &arg1, &arg2);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordWaitForButton(object, arg1, arg2);
    return result;
}
