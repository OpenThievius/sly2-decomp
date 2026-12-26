#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordPause(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3CF0;

CRef RefCallPause(BASIC *obj, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    float a;
    int b;
    int c;
    aotyp = RO_002A3CF0;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordPause(obj,a,b,c);
    return ref;
}
