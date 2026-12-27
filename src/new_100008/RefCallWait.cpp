#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JSG;
extern "C" const ARGTYPES<2> RO_002A3B18;
extern "C" void AddSeqRecordWait(JSG *, int, int);

extern "C" CRef RefCallWait(JSG *jsg, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B18;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordWait(jsg, arg0, arg1);
    return ref;
}
