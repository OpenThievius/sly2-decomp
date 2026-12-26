#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;

extern "C" const ARGTYPES<2> RO_002A3A88;
extern "C" BASIC *func_001F8510(BASIC *, int, int);
CRef RefCallPhandleNewAloEmitter(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3A88;
    CRef ref = RefSetArgsFromSplice(2, args, &types, &a, &b);
    ref.SetBasic(func_001F8510(object, a, b));
    return ref;
}
