#include "lo.h"
#include "so.h"
extern "C" void *PloFindSwObject_thunk(void *, int, int, void *);
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void FadeAloIn(void *, float);
extern "C" void FadeAloOut(void *, float);
extern "C" LO *ShowHideLo(void *psw, int fShow, int oid, void *ploContext, void *ploUnused, float dt)
{
    LO *plo = (LO *)PloFindSwObject_thunk(psw, 4, oid, ploContext);
    if (plo) {
        if (dt != 0.0f && FIsBasicDerivedFrom(plo, CID_SO)) {
            if (fShow) FadeAloIn(plo, dt);
            else FadeAloOut(plo, dt);
        } else {
            if (fShow) plo->Add();
            else plo->Remove();
        }
    }
    return plo;
}
