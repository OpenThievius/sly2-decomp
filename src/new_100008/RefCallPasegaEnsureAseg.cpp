#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" BASIC *PasegaEnsureAseg__FP4ASEGP3ALO4SEEKffi(BASIC *, int paloRoot, int seek, float tLocal, float svtLocal, int grfapl);
extern "C" const ARGTYPES<5> RO_002A3AE0;

extern "C" CRef RefCallPasegaEnsureAseg(BASIC *object, int count, CRef *args)
{
    int paloRoot;
    int seek;
    float tLocal;
    float svtLocal;
    int grfapl;
    ARGTYPES<5> aotyp = RO_002A3AE0;
    CRef ref = RefSetArgsFromSplice(5, args, &aotyp, &paloRoot, &seek, &tLocal, &svtLocal, &grfapl);
    ref.SetBasic(PasegaEnsureAseg__FP4ASEGP3ALO4SEEKffi(object, paloRoot, seek, tLocal, svtLocal, grfapl));
    return ref;
}
