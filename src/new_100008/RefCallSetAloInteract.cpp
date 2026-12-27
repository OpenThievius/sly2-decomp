#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SetAloInteract(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3A78;

CRef RefCallSetAloInteract(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A78;
    int oid;
    int arg;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    SetAloInteract(object, oid, arg);
    return result;
}
