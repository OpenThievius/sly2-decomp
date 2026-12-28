#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3C70;
extern "C" void AddBrkTouchObject__FP3BRK3OID(BASIC *, int oid, int data);
extern "C" CRef RefAddBrkTouchObject(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int oid;
    int data;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &data);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddBrkTouchObject__FP3BRK3OID(object, oid, data);
    return ref;
}
