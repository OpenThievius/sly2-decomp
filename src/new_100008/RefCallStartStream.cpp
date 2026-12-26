#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;

extern "C" const ARGTYPES<2> RO_002A3B08;
extern "C" BASIC *StartStream(BASIC *, int, int);
CRef RefCallStartStream(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3B08;
    CRef ref = RefSetArgsFromSplice(2, args, &types, &a, &b);
    ref.SetBasic(StartStream(object, a, b));
    return ref;
}
