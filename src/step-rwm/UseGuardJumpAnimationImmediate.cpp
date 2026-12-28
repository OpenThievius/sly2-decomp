#include "sly2.h"
struct STEPGUARD;
struct CRef;
extern "C" s32 GrfsgsFromRef(void *refList);
extern "C" int PguardanimEnsure(STEPGUARD *, int);
extern "C" void UseGuardJumpAnimation(STEPGUARD *, CRef *, int, float, float, float, float);
extern "C" void BindAnimref(int, STEPGUARD *);

extern "C" void UseGuardJumpAnimationImmediate(STEPGUARD *pstepguard, CRef *pref, int oid, float f0, float f1, float f2, float f3)
{
    int panim = PguardanimEnsure(pstepguard, GrfsgsFromRef(pref));
    UseGuardJumpAnimation(pstepguard, pref, oid, f0, f1, f2, f3);
    BindAnimref(panim, pstepguard);
}
