#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void RunGuardScriptIfActor(BASIC *, int);

extern "C" CRef RefRunGuardScriptIfActor(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2038};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RunGuardScriptIfActor(object, value);
    return ref;
}
