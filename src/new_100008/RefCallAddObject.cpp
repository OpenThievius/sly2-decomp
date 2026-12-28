#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddSeqRecordAddObject(BASIC *, float, int, int);
extern "C" const ARGTYPES<3> RO_002A3D78;

extern "C" CRef RefCallAddObject(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3D78;
    int arg0;
    float arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordAddObject(object, arg1, arg0, arg2);
    return ref;
}
