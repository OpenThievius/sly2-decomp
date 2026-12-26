#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<6> RO_002A3E78;
extern "C" void AddSeqRecordLift(BASIC *, int, int, int, int, int, int);

CRef RefCallLift(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp;
    int v0, v1, v2, v3, v4, v5;
    aotyp = RO_002A3E78;
    RefSetArgsFromSplice(6, args, &aotyp, &v0, &v1, &v2, &v3, &v4, &v5);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordLift(object, v0, v1, v2, v3, v4, v5);
    return ref;
}
