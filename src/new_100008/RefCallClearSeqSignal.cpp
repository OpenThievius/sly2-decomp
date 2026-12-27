#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void func_001E0070(JSG *, int signal);

extern "C" CRef RefCallClearSeqSignal(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {6};
    int signal;
    RefSetArgsFromSplice(1, args, aotyp, &signal);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E0070(jsg, signal);
    return ref;
}
