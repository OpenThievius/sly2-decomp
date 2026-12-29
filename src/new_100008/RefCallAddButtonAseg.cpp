#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B98;
struct BUTTON;
extern "C" void AddButtonAseg(BUTTON *pbutton, s32 oid, s32 nArg);
extern "C" CRef RefCallAddButtonAseg(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B98;
    int oid;
    int nArg;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &nArg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddButtonAseg((BUTTON *)object, oid, nArg);
    return ref;
}
