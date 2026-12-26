#include "sly2.h"
#include "guard.h"
#include "diranim.h"
struct STEPGUARD;
struct CRef;
extern "C" int GrfsgsFromRef(CRef *);
extern "C" ANIMREF *PguardanimEnsure(STEPGUARD *, int);
extern "C" DIRANIMS *func_0020CA00(int);
extern "C" void func_0020C7D8(DIRANIMS *);

void func_00207C48(STEPGUARD *guard, CRef *ref, int a, int b, int c, int d)
{
    ANIMREF *anim = PguardanimEnsure(guard, GrfsgsFromRef(ref));
    anim->kind = 3;
    DIRANIMS *pdiranims = func_0020CA00(0xD0);
    anim->pdata = pdiranims;
    func_0020C7D8(pdiranims);
    ((DIRANIMS *)anim->pdata)->achoice[0].oid = a;
    ((DIRANIMS *)anim->pdata)->achoice[1].oid = b;
    ((DIRANIMS *)anim->pdata)->achoice[2].oid = c;
    ((DIRANIMS *)anim->pdata)->achoice[3].oid = d;
    anim->grf = 8;
}
