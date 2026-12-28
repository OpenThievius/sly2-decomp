#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A4048;
extern "C" void AddGuardPost(OBJ *, int oidA, int oidVolumeA, int oidB, int oidVolumeB);

extern "C" CRef RefAddGuardPost(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A4048;
    int oidA;
    int oidVolumeA;
    int oidB;
    int oidVolumeB;
    RefSetArgsFromSplice(4, args, &aotyp, &oidA, &oidVolumeA, &oidB, &oidVolumeB);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddGuardPost(object, oidA, oidVolumeA, oidB, oidVolumeB);
    return ref;
}
