#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3E38;
extern "C" void AddSeqRecordWaitForButton(BASIC *, int, int);

extern "C" CRef RefCallWaitForButton(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3E38;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordWaitForButton(object, arg0, arg1);
    return ref;
}
