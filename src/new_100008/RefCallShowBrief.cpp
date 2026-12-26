#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordShowBrief(BASIC *, int, float, int);
extern const ARGTYPES<3> RO_002A3E90;

CRef RefCallShowBrief(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    float b;
    int c;
    aotyp = RO_002A3E90;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordShowBrief(object, a, b, c);
    return ref;
}
