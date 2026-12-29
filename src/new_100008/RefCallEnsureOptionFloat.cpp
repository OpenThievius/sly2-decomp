#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void EnsureOptionFloat(BASIC *, int, float);
extern const ARGTYPES<2> RO_002A3A40;

extern "C" CRef RefCallEnsureOptionFloat(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A40;
    int oid;
    float value;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionFloat(object, oid, value);
    return ref;
}
