#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddSeqRecordEndGesture(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3E58;

extern "C" CRef RefCallEndGesture(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3E58;
    int arg0;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordEndGesture(object, arg0, arg1, arg2);
    return ref;
}
