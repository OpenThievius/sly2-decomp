#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void ClearSeqSignal(JSG *, int signal);

extern "C" CRef RefCallClearSeqSignal(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {6};
    int signal;
    RefSetArgsFromSplice(1, args, aotyp, &signal);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ClearSeqSignal(jsg, signal);
    return ref;
}
