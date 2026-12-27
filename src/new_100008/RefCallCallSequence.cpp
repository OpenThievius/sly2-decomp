#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddSeqRecordCallSequence(JSG *, int, int, int fAsync);
extern const ARGTYPES<3> RO_002A3C88;

extern "C" CRef RefCallCallSequence(JSG *jsg, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3C88;
    int arg0;
    int arg1;
    int fAsync;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordCallSequence(jsg, arg0, arg1, fAsync);
    return ref;
}
