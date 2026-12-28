#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void AddStgActionEnablePart(STGSWITCH *pstg, s32 arg);

extern "C" CRef RefCallAddStgActionEnablePart(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionEnablePart((STGSWITCH *)object, oid);
    return ref;
}
