#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" BASIC *PsmaApplySm(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3BC0;
extern "C" CRef RefPsmaApplySm(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3BC0;
    CRef ref = RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    ref.SetBasic(PsmaApplySm(object, a, b, c));
    return ref;
}
