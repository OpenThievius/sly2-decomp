#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void AddStgActionHide(STGSWITCH *pstg, int oid);

extern "C" CRef RefCallAddStgActionHide(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionHide((STGSWITCH *)object, oid);
    return ref;
}
