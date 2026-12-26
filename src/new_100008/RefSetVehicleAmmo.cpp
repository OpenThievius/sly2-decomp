#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A40E0;
extern "C" void func_001D4D18(BASIC *, int, int);
CRef RefSetVehicleAmmo(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A40E0;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001D4D18(object, a, b);
    return ref;
}
