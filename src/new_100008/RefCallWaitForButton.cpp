#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3E38;
extern "C" void AddSeqRecordWaitForButton(BASIC *, int, int);
CRef RefCallWaitForButton(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3E38;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordWaitForButton(object, a, b);
    return ref;
}
