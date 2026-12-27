#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" BASIC *PsmaApplySm(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3BC0;

extern "C" CRef RefPsmaApplySm(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3BC0;
    int paloRoot;
    int oidInitial;
    int grfapl;
    CRef ref = RefSetArgsFromSplice(3, args, &aotyp, &paloRoot, &oidInitial, &grfapl);
    ref.SetBasic(PsmaApplySm(object, paloRoot, oidInitial, grfapl));
    return ref;
}
