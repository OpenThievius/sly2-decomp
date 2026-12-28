#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A40E0;
extern "C" void func_001D4D18(BASIC *, int, int);

extern "C" CRef RefSetVehicleAmmo(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A40E0;
    int index;
    int ammo;
    RefSetArgsFromSplice(2, args, &aotyp, &index, &ammo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001D4D18(object, index, ammo);
    return ref;
}
