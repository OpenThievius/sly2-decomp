#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct STEPGUARD;
extern "C" void AddGuardIgnoredClass(STEPGUARD *guard, int cid);

extern "C" CRef RefCallAddGuardIgnoredClass(void *object, int count, CRef *args)
{
    int aotyp[1] = {7};
    int cid;
    RefSetArgsFromSplice(1, args, aotyp, &cid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddGuardIgnoredClass((STEPGUARD *)object, cid);
    return ref;
}
