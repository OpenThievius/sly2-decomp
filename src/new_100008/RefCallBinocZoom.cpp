#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3E30;
struct JSG;
extern "C" void AddSeqRecordBinocZoom(JSG *jsg, int fAsync, float zoom);
extern "C" CRef RefCallBinocZoom(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3E30;
    float arg0;
    int fAsync;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordBinocZoom((JSG *)object, fAsync, arg0);
    return ref;
}
