#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordRemoveObject(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3D78;

CRef RefCallRemoveObject(BASIC *obj, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    float b;
    int c;
    aotyp = RO_002A3D78;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordRemoveObject(obj,b,a,c);
    return ref;
}
