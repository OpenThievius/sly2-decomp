#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void AddStgActionDisablePart(STGSWITCH *pstg, s32 arg);

extern "C" CRef RefCallAddStgActionDisablePart(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionDisablePart((STGSWITCH *)object, oid);
    return ref;
}
