#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct WIPE;
extern "C" void StartWipe(WIPE *wipe, int oid, int arg);
extern const ARGTYPES<2> RO_002A3F88;

extern "C" CRef RefCallStartWipe(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F88;
    int oid;
    int arg0;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartWipe((WIPE *)object, oid, arg0);
    return ref;
}
