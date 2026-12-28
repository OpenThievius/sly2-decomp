#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void AddGuardSensedObject_thunk(void *, int);

extern "C" CRef RefCallAddGuardSensedObject(void *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddGuardSensedObject_thunk(object, plo);
    return ref;
}
