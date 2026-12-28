#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct ASEGA;
struct ASEG;
struct ALO;
extern "C" ASEGA *PasegaApplyAseg(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl);
extern "C" const ARGTYPES<4> RO_002A3AC0;

extern "C" CRef RefCallPasegaApplyAseg(BASIC *object, int count, CRef *args)
{
    ALO *paloRoot;
    float tLocal;
    float svtLocal;
    int grfapl;
    ARGTYPES<4> aotyp = RO_002A3AC0;
    CRef ref = RefSetArgsFromSplice(4, args, &aotyp, &paloRoot, &tLocal, &svtLocal, &grfapl);
    ref.SetBasic((BASIC *)PasegaApplyAseg((ASEG *)object, paloRoot, tLocal, svtLocal, grfapl));
    return ref;
}
