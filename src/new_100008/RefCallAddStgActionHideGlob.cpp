#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddStgActionHideGlob(BASIC *, int);

extern "C" CRef RefCallAddStgActionHideGlob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionHideGlob(object, oid);
    return ref;
}
