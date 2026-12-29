#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void EnsureOptionInt(void *object, s32 oid, s32 value);
extern const ARGTYPES<2> RO_002A3A38;

extern "C" CRef RefCallEnsureOptionInt(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A38;
    int oid;
    int value;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionInt(object, oid, value);
    return ref;
}
