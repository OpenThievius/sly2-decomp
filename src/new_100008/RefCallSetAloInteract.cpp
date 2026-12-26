#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void SetAloInteract(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3A78;

CRef RefCallSetAloInteract(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int oid;
    int arg;
    aotyp = RO_002A3A78;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetAloInteract(object, oid, arg);
    return ref;
}
