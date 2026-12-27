#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BUTTON;
extern "C" const ARGTYPES<2> RO_002A3B98;
extern "C" void AddButtonOffAseg(BUTTON *, int oid, int nArg);

extern "C" CRef F104FE8(BUTTON *button, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B98;
    int oid;
    int nArg;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &nArg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddButtonOffAseg(button, oid, nArg);
    return ref;
}
