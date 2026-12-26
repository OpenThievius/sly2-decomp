#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;

extern "C" const ARGTYPES<2> RO_002A3B80;
extern "C" int NNextSensorState(BASIC *, int, int);
CRef func_00104188(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3B80;
    CRef ref = RefSetArgsFromSplice(2, args, &types, &a, &b);
    ref.SetS32(NNextSensorState(object, a, b));
    return ref;
}
