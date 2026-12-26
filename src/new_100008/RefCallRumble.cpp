#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordRumble(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3D90;

CRef RefCallRumble(BASIC *obj, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    float a;
    int b;
    int c;
    aotyp = RO_002A3D90;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordRumble(obj,a,b,c);
    return ref;
}
