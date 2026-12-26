#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void EnsureOptionInt_132d88(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3A58;

CRef RefCallEnsureOptionInt_132d88(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int oid;
    int arg;
    aotyp = RO_002A3A58;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionInt_132d88(object, oid, arg);
    return ref;
}
