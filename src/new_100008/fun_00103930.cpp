#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" void AddGuardClassFilter(void *, int);

extern "C" CRef func_00103930(void *object, int count, CRef *args)
{
    int aotyp[1] = {7};
    int cid;
    RefSetArgsFromSplice(1, args, aotyp, &cid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddGuardClassFilter(object, cid);
    return ref;
}
