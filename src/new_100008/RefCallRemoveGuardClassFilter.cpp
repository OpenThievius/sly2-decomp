#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STEPGUARD;
extern "C" void RemoveGuardClassFilter(STEPGUARD *, int cid);

extern "C" CRef RefCallRemoveGuardClassFilter(STEPGUARD *guard, int count, CRef *args)
{
    int aotyp[1] = {0x7};
    int cid;
    RefSetArgsFromSplice(1, args, aotyp, &cid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RemoveGuardClassFilter(guard, cid);
    return ref;
}
