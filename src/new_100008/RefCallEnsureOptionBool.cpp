#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void EnsureOptionBool(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3A30;

extern "C" CRef RefCallEnsureOptionBool(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A30;
    int oid;
    int value;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionBool(object, oid, value);
    return ref;
}
