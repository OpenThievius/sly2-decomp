#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void UseGuardAnimSetCImmediate(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3B60;

CRef Thunk_1033E0(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3B60;
    int grfAref;
    int oid;
    int grf;
    RefSetArgsFromSplice(3, args, &aotyp, &grfAref, &oid, &grf);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UseGuardAnimSetCImmediate(object, grfAref, oid, grf);
    return ref;
}
