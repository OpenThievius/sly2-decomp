#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordShowBrief(BASIC *, int, float, int);
extern const ARGTYPES<3> RO_002A3E90;

extern "C" CRef RefCallShowBrief(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3E90;
    int arg0;
    float arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordShowBrief(object, arg0, arg1, arg2);
    return ref;
}
