#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STEPGUARD;
extern "C" void AddGuardAimOid(STEPGUARD *pguard, int oid);

extern "C" CRef RefCallAddGuardAimOid(void *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddGuardAimOid((STEPGUARD *)object, oid);
    return ref;
}
