#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void EnsureOptionBool(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3A30;

CRef RefCallEnsureOptionBool(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int oid;
    int arg;
    aotyp = RO_002A3A30;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionBool(object, oid, arg);
    return ref;
}
