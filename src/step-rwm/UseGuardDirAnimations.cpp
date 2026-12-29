#include "sly2.h"
#include "guard.h"
#include "diranim.h"
struct STEPGUARD;
struct CRef;
extern "C" s32 GrfsgsFromRef(void *refList);
extern "C" ANIMREF *PguardanimEnsure(STEPGUARD *, int);
extern "C" void *PvAllocDirAnim(u32 cb);
extern "C" void ResetDirAnimSet(DIRANIMS *);

extern "C" void UseGuardDirAnimations(STEPGUARD *guard, CRef *ref, int oid0, int oid1, int oid2, int oid3)
{
    ANIMREF *anim = PguardanimEnsure(guard, GrfsgsFromRef(ref));
    anim->kind = 3;
    DIRANIMS *pdiranims = (DIRANIMS *)PvAllocDirAnim(sizeof(DIRANIMS));
    anim->pdata = pdiranims;
    ResetDirAnimSet(pdiranims);
    ((DIRANIMS *)anim->pdata)->achoice[0].oid = oid0;
    ((DIRANIMS *)anim->pdata)->achoice[1].oid = oid1;
    ((DIRANIMS *)anim->pdata)->achoice[2].oid = oid2;
    ((DIRANIMS *)anim->pdata)->achoice[3].oid = oid3;
    anim->grf = 8;
}
