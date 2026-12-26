#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001F6BC8(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A3A70;

CRef RefCallSetAloPartGrftak(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int oid;
    int arg;
    aotyp = RO_002A3A70;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &arg);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F6BC8(object, oid, arg);
    return ref;
}
