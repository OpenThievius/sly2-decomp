#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3B18;
struct JSG;
extern "C" void AddSeqRecordBinocFocus(JSG *jsg, int oidFocus, int fAsync);
extern "C" CRef RefCallBinocFocus(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B18;
    int arg0;
    int fAsync;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordBinocFocus((JSG *)object, arg0, fAsync);
    return ref;
}
