#include "sly2.h"
#include "guard.h"
struct ANIMREF;
struct STEPGUARD;
struct CRef;
extern "C" s32 GrfsgsFromRef(void *refList);
extern "C" GUARDANIM *PguardanimEnsure(STEPGUARD *guard, u64 key);
extern "C" void UseGuardJumpAnimation(STEPGUARD *, CRef *, int, float, float, float, float);
extern "C" void BindAnimref(ANIMREF *ref, STEPGUARD *owner);

extern "C" void UseGuardJumpAnimationImmediate(STEPGUARD *pstepguard, CRef *pref, int oid, float f0, float f1, float f2, float f3)
{
    GUARDANIM *panim = PguardanimEnsure(pstepguard, GrfsgsFromRef(pref));
    UseGuardJumpAnimation(pstepguard, pref, oid, f0, f1, f2, f3);
    BindAnimref(&panim->ref, pstepguard);
}
