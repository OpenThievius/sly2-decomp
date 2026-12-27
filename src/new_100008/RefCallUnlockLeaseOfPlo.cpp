#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct CLONEPOOL;
struct LO;
extern "C" void UnlockLeaseOfPlo(CLONEPOOL *, LO *plo);

extern "C" CRef RefCallUnlockLeaseOfPlo(CLONEPOOL *ppool, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UnlockLeaseOfPlo(ppool, plo);
    return ref;
}
