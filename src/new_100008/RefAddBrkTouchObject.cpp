#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3C70;
extern "C" void AddBrkTouchObject__FP3BRK3OID(BASIC *, int, int);
CRef RefAddBrkTouchObject(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3C70;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddBrkTouchObject__FP3BRK3OID(object, a, b);
    return ref;
}
