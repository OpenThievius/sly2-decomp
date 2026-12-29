#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3B18;
struct JSG;
extern "C" void AddSeqRecordBinocAnchor(JSG *jsg, int oidAnchor, int fAsync);
extern "C" CRef RefCallBinocAnchor(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B18;
    int arg0;
    int fAsync;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordBinocAnchor((JSG *)object, arg0, fAsync);
    return ref;
}
