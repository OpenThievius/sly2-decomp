#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct CLONEPOOL;
struct LO;
extern "C" void LockLeaseOfPlo(CLONEPOOL *, LO *plo);

extern "C" CRef RefCallLockLeaseOfPlo(CLONEPOOL *ppool, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    LockLeaseOfPlo(ppool, plo);
    return ref;
}
