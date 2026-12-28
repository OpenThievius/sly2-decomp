#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void RemoveGuardSensedObject(void *, int);

extern "C" CRef func_001036A8(void *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RemoveGuardSensedObject(object, plo);
    return ref;
}
