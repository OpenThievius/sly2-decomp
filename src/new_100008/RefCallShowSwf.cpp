#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordShowSwf(BASIC *, int, int, int);
extern "C" const ARGTYPES<3> RO_002A3C88;

CRef RefCallShowSwf(BASIC *obj, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3C88;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordShowSwf(obj,a,b,c);
    return ref;
}
