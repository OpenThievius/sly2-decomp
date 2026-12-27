#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SM;
extern "C" BASIC *PsmaApplySmEx(SM *, int paloRoot, int oidInitial, int grfapl, int mask);
extern const ARGTYPES<4> RO_002A3BD0;
extern "C" CRef RefCallApplyWithFilter(SM *psm, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3BD0;
    int paloRoot;
    int oidInitial;
    int grfapl;
    int mask;
    CRef ref = RefSetArgsFromSplice(4, args, &aotyp, &paloRoot, &oidInitial, &grfapl, &mask);
    ref.SetBasic(PsmaApplySmEx(psm, paloRoot, oidInitial, grfapl, mask));
    return ref;
}
