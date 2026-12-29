#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddSeqRecordHandsOff(JSG *jsg, int fHandsOff, int grfHandsOff);
extern "C" const ARGTYPES<2> RO_002A3CB0;

extern "C" CRef RefCallHandsOff(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3CB0;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordHandsOff((JSG *)object, arg0, arg1);
    return ref;
}
