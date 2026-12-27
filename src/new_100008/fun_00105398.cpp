#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3B98;
extern "C" void AddVolbtnOffAseg(void *, int, int);

extern "C" CRef F105398(void *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B98;
    int oid;
    int nArg;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &nArg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddVolbtnOffAseg(object, oid, nArg);
    return ref;
}
