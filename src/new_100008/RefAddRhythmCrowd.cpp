#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3C70;
struct RHYTHM;
extern "C" void AddRhythmCrowd(struct RHYTHM *rhythm, s32 oid, s32 oidCheer);
extern "C" CRef RefAddRhythmCrowd(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int oid;
    int oidCheer;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &oidCheer);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddRhythmCrowd((RHYTHM *)object, oid, oidCheer);
    return ref;
}
