#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STEPGUARD;
extern "C" void RunGuardScript(STEPGUARD *guard, s32 commandArgument);

extern "C" CRef func_00103DB0(STEPGUARD *guard, int count, CRef *args)
{
    int aotyp[1] = {0x2071};
    int commandArgument;
    RefSetArgsFromSplice(1, args, aotyp, &commandArgument);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RunGuardScript(guard, commandArgument);
    return ref;
}
