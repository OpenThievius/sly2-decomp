#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" BASIC *PsmaApplySm(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3BC0;

extern "C" CRef RefPsmaApplySm(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3BC0;
    int arg1;
    int arg2;
    int arg3;
    CRef result = RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    result.SetBasic(PsmaApplySm(object, arg1, arg2, arg3));
    return result;
}
