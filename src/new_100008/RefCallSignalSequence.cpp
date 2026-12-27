#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JSG;
extern "C" const ARGTYPES<2> RO_002A3C70;
extern "C" void AddSeqRecordSignalSequence(JSG *, int, int);

extern "C" CRef RefCallSignalSequence(JSG *jsg, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int arg0, arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSignalSequence(jsg, arg0, arg1);
    return ref;
}
