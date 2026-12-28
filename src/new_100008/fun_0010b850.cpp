#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3C08;
struct WARP;
extern "C" void func_002284E0(WARP *pwarp, int oid, int state);
extern "C" CRef func_0010B850(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C08;
    int oid;
    int state;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &state);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_002284E0((WARP *)object, oid, state);
    return ref;
}
