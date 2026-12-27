#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JSG;
extern "C" void AddSeqRecordSetDanceState(JSG *, int);

extern "C" CRef RefCallSetDanceState(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {0x1059};
    int state;
    RefSetArgsFromSplice(1, args, aotyp, &state);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSetDanceState(jsg, state);
    return ref;
}
