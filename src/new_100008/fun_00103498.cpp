#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void AddGuardSensedObject_thunk(void *, int);

CRef func_00103498(void *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int sensed;
    RefSetArgsFromSplice(1, args, aotyp, &sensed);
    CRef result;
    result.SetTag(TAGK_Void);
    AddGuardSensedObject_thunk(object, sensed);
    return result;
}
