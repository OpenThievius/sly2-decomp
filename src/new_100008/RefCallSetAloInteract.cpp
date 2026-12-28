#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SetAloInteract(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3A78;

extern "C" CRef RefCallSetAloInteract(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A78;
    int mask;
    int value;
    RefSetArgsFromSplice(2, args, &aotyp, &mask, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetAloInteract(object, mask, value);
    return ref;
}
