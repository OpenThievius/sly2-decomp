#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_001F6BC8(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3A70;

extern "C" CRef RefCallSetAloPartGrftak(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A70;
    int oid;
    int grftak;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &grftak);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F6BC8(object, oid, grftak);
    return ref;
}
