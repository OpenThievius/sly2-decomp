#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void AddGuardIgnoredClass(void *, int);

CRef func_001037A8(void *object, int count, CRef *args)
{
    int aotyp[1] = {7};
    int cid;
    RefSetArgsFromSplice(1, args, aotyp, &cid);
    CRef result;
    result.SetTag(TAGK_Void);
    AddGuardIgnoredClass(object, cid);
    return result;
}
