#include "guard.h"
#include "types.h"
#include "stepguard.h"
#include "cref.h"
struct CRef;
struct GUARDANIM;
struct STEPGUARD;
extern "C" {
int GrfsgsFromRef(void *);
GUARDANIM *PguardanimEnsure(STEPGUARD *guard, u64 key);
void UseGuardDirAnimations(STEPGUARD *guard, CRef *ref, int oid0, int oid1, int oid2, int oid3);
void BindAnimref(ANIMREF *ref, STEPGUARD *owner);
}
extern "C" void UseGuardDirAnimationsImmediate(STEPGUARD *pguard, CRef *pref, int oid0, int oid1, int oid2, int oid3)
{
    void *panim = PguardanimEnsure(pguard, GrfsgsFromRef(pref));
    UseGuardDirAnimations(pguard, pref, oid0, oid1, oid2, oid3);
    BindAnimref(&((GUARDANIM *)panim)->ref, pguard);
}
