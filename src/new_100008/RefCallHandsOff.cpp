#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordHandsOff(BASIC *, int, int);
extern "C" const ARGTYPES<2> RO_002A3CB0;

CRef RefCallHandsOff(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3CB0;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordHandsOff(object, a, b);
    return ref;
}
