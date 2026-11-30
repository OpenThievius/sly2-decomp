#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddStgActionEnablePart(BASIC *, int);

CRef RefCallAddStgActionEnablePart(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddStgActionEnablePart(object, oid);
    return refResult;
}
