#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void RemoveGuardIgnoredClass(void *, int);

extern "C" CRef func_00103830(void *object, int count, CRef *args)
{
    int aotyp[1] = {7};
    int cid;
    RefSetArgsFromSplice(1, args, aotyp, &cid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RemoveGuardIgnoredClass(object, cid);
    return ref;
}
