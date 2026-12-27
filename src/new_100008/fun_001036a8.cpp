#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void RemoveGuardSensedObject(void *, int);

CRef func_001036A8(void *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int sensed;
    RefSetArgsFromSplice(1, args, aotyp, &sensed);
    CRef result;
    result.SetTag(TAGK_Void);
    RemoveGuardSensedObject(object, sensed);
    return result;
}
