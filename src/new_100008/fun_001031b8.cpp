#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct STEPGUARD;
extern "C" void UseGuardAnimrefsA(STEPGUARD *guard, int grfAref, int oid, int grf);
extern const ARGTYPES<3> RO_002A3B60;

extern "C" CRef func_001031B8(BASIC *object, int count, CRef *args)
{
    int grfAref;
    int oid;
    int grf;
    ARGTYPES<3> aotyp = RO_002A3B60;
    RefSetArgsFromSplice(3, args, &aotyp, &grfAref, &oid, &grf);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UseGuardAnimrefsA((STEPGUARD *)object, grfAref, oid, grf);
    return ref;
}
