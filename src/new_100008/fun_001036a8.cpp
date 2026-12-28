#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct STEPGUARD;
struct LO;
extern "C" void RemoveGuardSensedObject(STEPGUARD *guard, LO *plo);

extern "C" CRef func_001036A8(void *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RemoveGuardSensedObject((STEPGUARD *)object, plo);
    return ref;
}
