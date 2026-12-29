#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void AddSeqRecordRumble(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3D90;

extern "C" CRef RefCallRumble(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3D90;
    float arg0;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordRumble(object, arg0, arg1, arg2);
    return ref;
}
