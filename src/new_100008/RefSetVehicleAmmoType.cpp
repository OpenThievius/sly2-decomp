#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_001D4CE0(BASIC *, int, int, float);
extern const ARGTYPES<3> RO_002A40E8;

CRef RefSetVehicleAmmoType(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A40E8;
    int arg1;
    int arg2;
    float arg3;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    func_001D4CE0(object, arg1, arg2, arg3);
    return result;
}
