#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddGuardAimOid(void *, int oid);

extern "C" CRef RefCallAddGuardAimOid(void *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddGuardAimOid(object, oid);
    return ref;
}
