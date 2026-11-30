#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void UnlockLeaseOfPlo(BASIC *, int);

extern "C" CRef RefCallUnlockLeaseOfPlo(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int a;
    RefSetArgsFromSplice(1, args, aotyp, &a);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    UnlockLeaseOfPlo(object, a);
    return refResult;
}
