#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void EnsureOptionFloat(BASIC *, int, float);
extern const ARGTYPES<2> RO_002A3A40;

CRef RefCallEnsureOptionFloat(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int oid;
    float arg;
    aotyp = RO_002A3A40;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionFloat(object, oid, arg);
    return ref;
}
