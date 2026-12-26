#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordCut(BASIC *, int, int, int);
extern "C" const ARGTYPES<3> RO_002A3C50;

CRef RefCallCut(BASIC *obj, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3C50;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordCut(obj,a,b,c);
    return ref;
}
