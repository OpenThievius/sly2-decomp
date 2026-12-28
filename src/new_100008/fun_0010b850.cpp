#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3C08;
extern "C" void func_002284E0(BASIC *, int, int);
extern "C" CRef func_0010B850(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C08;
    int oid;
    int state;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &state);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_002284E0(object, oid, state);
    return ref;
}
