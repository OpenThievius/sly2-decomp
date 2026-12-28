#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A4070;
struct PATH;
extern "C" void func_0014A178(PATH *ppath, int kind, int oid);
extern "C" CRef RefAddWaypointNode(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A4070;
    int kind;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &kind, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0014A178((PATH *)object, kind, arg1);
    return ref;
}
