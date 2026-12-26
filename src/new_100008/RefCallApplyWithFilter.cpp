#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" BASIC *PsmaApplySmEx(BASIC *, int, int, int, int);
extern const ARGTYPES<4> RO_002A3BD0;
extern "C" CRef RefCallApplyWithFilter(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp;
    int a;
    int b;
    int c;
    int d;
    aotyp = RO_002A3BD0;
    CRef ref = RefSetArgsFromSplice(4, args, &aotyp, &a, &b, &c, &d);
    ref.SetBasic(PsmaApplySmEx(object, a, b, c, d));
    return ref;
}
