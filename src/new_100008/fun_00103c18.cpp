#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STEPGUARD;
extern "C" void func_001F1768(STEPGUARD *, int nArg);

extern "C" CRef func_00103C18(STEPGUARD *guard, int count, CRef *args)
{
    int aotyp[1] = {0x5};
    int nArg;
    RefSetArgsFromSplice(1, args, aotyp, &nArg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F1768(guard, nArg);
    return ref;
}
