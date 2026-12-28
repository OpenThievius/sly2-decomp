#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3D88;
struct JSG;
extern "C" void AddSeqRecordJolt(JSG *jsg, int arg0, int fAsync);
extern "C" CRef RefCallJolt(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3D88;
    int arg0;
    int fAsync;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordJolt((JSG *)object, arg0, fAsync);
    return ref;
}
