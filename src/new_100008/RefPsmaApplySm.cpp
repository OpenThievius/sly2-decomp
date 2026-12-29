#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct SMA;
struct SM;
struct ALO;
extern "C" SMA*PsmaApplySm(SM* psm, ALO* paloRoot, int oidInitial, int grfapl);
extern const ARGTYPES<3> RO_002A3BC0;

extern "C" CRef RefPsmaApplySm(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3BC0;
    ALO *paloRoot;
    int oidInitial;
    int grfapl;
    CRef ref = RefSetArgsFromSplice(3, args, &aotyp, &paloRoot, &oidInitial, &grfapl);
    ref.SetBasic((BASIC *)PsmaApplySm((SM *)object, paloRoot, oidInitial, grfapl));
    return ref;
}
