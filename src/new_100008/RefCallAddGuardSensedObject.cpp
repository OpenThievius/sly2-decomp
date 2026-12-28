#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void AddGuardSensedObject_thunk(struct STEPGUARD *guard, struct LO *plo);

extern "C" CRef RefCallAddGuardSensedObject(void *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    struct LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddGuardSensedObject_thunk((struct STEPGUARD *)object, plo);
    return ref;
}
