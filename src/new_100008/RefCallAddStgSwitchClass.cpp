#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void AddStgSwitchClass(STGSWITCH *self, int cid, int field_0x4);
extern const ARGTYPES<2> RO_002A3F60;

extern "C" CRef RefCallAddStgSwitchClass(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F60;
    int cid;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &cid, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgSwitchClass((STGSWITCH *)object, cid, arg1);
    return ref;
}
