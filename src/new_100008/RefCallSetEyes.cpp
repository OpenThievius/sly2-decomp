#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordSetEyes(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3DB0;

CRef RefCallSetEyes(BASIC *obj, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    float c;
    aotyp = RO_002A3DB0;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSetEyes(obj,c,a,b);
    return ref;
}
