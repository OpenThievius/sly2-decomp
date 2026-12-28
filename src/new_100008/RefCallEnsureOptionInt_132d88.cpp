#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void EnsureOptionInt_132d88(void *object, int oid, int value);
extern const ARGTYPES<2> RO_002A3A58;

extern "C" CRef RefCallEnsureOptionInt_132d88(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A58;
    int oid;
    int value;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionInt_132d88(object, oid, value);
    return ref;
}
