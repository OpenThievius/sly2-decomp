#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STEPGUARD;
extern "C" void AddGuardAimOidResolve(struct STEPGUARD *pguard, s32 oid);

extern "C" CRef RefCallAddGuardAimOidResolve(void *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddGuardAimOidResolve((STEPGUARD *)object, oid);
    return ref;
}
