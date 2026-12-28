#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_001BA980(BASIC *, int);

extern "C" CRef RefCallSetGuardScriptCommand(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2071};
    int ploCommand;
    RefSetArgsFromSplice(1, args, aotyp, &ploCommand);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001BA980(object, ploCommand);
    return ref;
}
