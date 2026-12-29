#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3EB0;
extern "C" void StartJtCarry(BASIC *, int, int);

extern "C" CRef RefCallStartJtCarry(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3EB0;
    int pcarry;
    int ploFrom;
    RefSetArgsFromSplice(2, args, &aotyp, &pcarry, &ploFrom);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartJtCarry(object, pcarry, ploFrom);
    return ref;
}
