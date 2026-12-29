#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
#include "jt.h"
struct LO;

extern "C" CRef func_00103E38(void *object, int count, CRef *args)
{
    int aotyp[1] = {0x2071};
    LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RetractGuardScript(object, plo);
    return ref;
}
