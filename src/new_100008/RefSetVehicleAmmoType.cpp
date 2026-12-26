#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001D4CE0(BASIC *, int, int, float);
extern const ARGTYPES<3> RO_002A40E8;

CRef RefSetVehicleAmmoType(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    float c;
    aotyp = RO_002A40E8;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001D4CE0(object, a, b, c);
    return ref;
}
