#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordSetEyes(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3DB0;

extern "C" CRef RefCallSetEyes(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3DB0;
    int arg0;
    int arg1;
    float arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSetEyes(object, arg2, arg0, arg1);
    return ref;
}
